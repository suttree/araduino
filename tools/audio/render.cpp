#include <cmath>
#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <string>
#include <stdexcept>
#include <vector>
#include "../../sketches/ara_birdsong/BirdVoice.h"

// Desktop adapters execute the unchanged original sketch for the reference.
static uint32_t sampleClock = 0, legacyRng = 1;
unsigned long millis() { return uint64_t(sampleClock) * 1000 / 16384; }
int analogRead(int) { return 1; }
void randomSeed(unsigned long seed) { legacyRng = seed ? seed : 1; }
long random(long upper) {
  legacyRng ^= legacyRng << 13; legacyRng ^= legacyRng >> 17; legacyRng ^= legacyRng << 5;
  return legacyRng % upper;
}
long random(long lower, long upper) { return lower + random(upper - lower); }
void startMozzi(int) {}
void audioHook() {}
template<int N, int Rate> class Oscil {
  const int8_t *table;
  uint32_t phase = 0, step = 0;
 public:
  explicit Oscil(const int8_t *data) : table(data) {}
  void setFreq(int hz) { step = uint32_t(hz) * ((65536UL * N) / Rate); }
  int8_t next() { phase += step; return table[(phase >> 16) & (N - 1)]; }
};
namespace legacy {
void advancePlayback(unsigned long);
void startNewSong(unsigned long);
#include "../../sketches/araduino/araduino.ino"
}

void little(std::ofstream &out, uint32_t value, unsigned bytes) {
  while (bytes--) { out.put(char(value & 255)); value >>= 8; }
}
void wav(const std::string &path, const std::vector<int16_t> &data) {
  std::ofstream out(path, std::ios::binary);
  out.write("RIFF", 4); little(out, 36 + data.size() * 2, 4);
  out.write("WAVEfmt ", 8); little(out, 16, 4); little(out, 1, 2); little(out, 1, 2);
  little(out, 16384, 4); little(out, 32768, 4); little(out, 2, 2); little(out, 16, 2);
  out.write("data", 4); little(out, data.size() * 2, 4);
  for (int16_t value : data) little(out, uint16_t(value), 2);
  if (!out) throw std::runtime_error("Could not write " + path);
}
void renderSongPreviews(const std::string &directory) {
  const ara::BirdVoice::Profile profiles[] = {ara::BirdVoice::Soft, ara::BirdVoice::Song,
      ara::BirdVoice::TrillSong, ara::BirdVoice::Cascade};
  const char *names[] = {"00-previous-whistle", "01-motif-song", "02-trill-song", "03-cascade-song"};
  for (unsigned variant = 0; variant < 5; ++variant) {
    ara::BirdVoice voice(20261123);
    voice.setGainPercent(400);
    voice.setNoisyOnsets(false);
    if (variant == 4) voice.setRegisterRange(8, 11);
    const unsigned seconds = variant == 4 ? 40 : 12;
    std::vector<int16_t> samples(seconds * 16384);
    for (unsigned frame = 0; frame < samples.size(); ++frame) {
      if (frame == 0 || (variant == 4 && frame % (13 * 16384) == 0 && frame < 39 * 16384)) {
        if (voice.busy()) throw std::runtime_error("Song overlaps the next audition slot");
        if (variant == 4) {
          voice.triggerRandom();
          std::cout << "Mixed song at " << frame / 16384 << "s: profile "
                    << int(voice.selectedProfile()) << ", register +" << int(voice.selectedRegister()) << "\n";
        } else voice.trigger(profiles[variant]);
      }
      if (frame % 64 == 0) voice.control();
      const int sample = voice.audio();
      if (std::abs(sample) > 240) throw std::runtime_error("Song exceeds PWM range");
      // Map the almost-nine-bit PWM range to PCM without wrapping above 127.
      samples[frame] = sample * 128;
    }
    if (voice.busy() || voice.audio() != 0) throw std::runtime_error("Song has not finished");
    wav(directory + "/" + (variant == 4 ? "04-random-song-mix" : names[variant]) + ".wav", samples);
  }
}

void renderRegisterPreviews(const std::string &directory) {
  // Fixed offsets above the original experiment, compared with today's upper +11 register.
  const uint16_t scales[] = {1888, 2119, 2378, 2670};
  const char *names[] = {"00-current-plus11", "01-higher-plus13", "02-higher-plus15", "03-higher-plus17"};
  const ara::BirdVoice::Profile profiles[] = {ara::BirdVoice::Song, ara::BirdVoice::TrillSong,
                                            ara::BirdVoice::Cascade};
  std::ofstream report(directory + "/register-peaks.csv");
  report << "file,scale,peak_hz,ceiling_updates\n";
  for (unsigned variant = 0; variant < 4; ++variant) {
    std::vector<int16_t> samples(33 * 16384);
    unsigned peakHz = 0, ceilingUpdates = 0;
    for (unsigned song = 0; song < 3; ++song) {
      ara::BirdVoice voice(20261123, scales[variant]);
      voice.setGainPercent(400);
      voice.setNoisyOnsets(false);
      voice.trigger(profiles[song]);
      for (unsigned frame = 0; frame < 11 * 16384; ++frame) {
        if (frame % 64 == 0) {
          voice.control();
          if (voice.busy()) {
            peakHz = std::max(peakHz, unsigned(voice.targetFrequencyHz()));
            if (voice.targetFrequencyHz() == 7000) ++ceilingUpdates;
          }
        }
        const int sample = voice.audio();
        if (std::abs(sample) > 240) throw std::runtime_error("Register preview exceeds PWM range");
        samples[song * 11 * 16384 + frame] = sample * 128;
      }
      if (voice.busy() || voice.audio() != 0)
        throw std::runtime_error("Register preview cuts off a song");
    }
    if (ceilingUpdates) throw std::runtime_error("Higher-register sample hits the pitch ceiling");
    wav(directory + "/" + names[variant] + ".wav", samples);
    report << names[variant] << ',' << scales[variant] << ',' << peakHz << ',' << ceilingUpdates << '\n';
    std::cout << names[variant] << ": peak pitch " << peakHz << " Hz; "
              << ceilingUpdates << " control updates at pitch ceiling\n";
  }
  if (!report) throw std::runtime_error("Could not write register pitch report");
}

void checkMotifComposer() {
  unsigned trilled = 0;
  int peak = 0;
  for (unsigned seed = 1; seed <= 300; ++seed) {
    ara::BirdVoice voice(seed);
    voice.setMotifComposition(true);
    voice.setNoisyOnsets(false);
    voice.setGainPercent(350);
    const uint8_t pitch = 11 + 2 * (seed % 3);
    voice.setRegisterRange(pitch, pitch);
    voice.trigger(static_cast<ara::BirdVoice::Profile>(ara::BirdVoice::Song + seed % 3));
    const bool hasTrills = voice.phraseHasTrills();
    trilled += hasTrills;
    unsigned parts = 0;
    if (voice.selectedRenditions() != 1)
      throw std::runtime_error("Familiar song would replay its two-cell phrase");
    for (unsigned tick = 0; voice.busy() && tick < 12 * 256; ++tick) {
      const unsigned part = voice.currentRendition() - 1;
      if (part != 0) throw std::runtime_error("Familiar song replayed its two-cell phrase");
      parts |= 1u << part;
      voice.control();
      if (voice.targetLevelQ8()) {
        const unsigned hz = voice.targetFrequencyHz();
        if (voice.pitchWasLimited() || hz < 2200 || hz > 6400)
          throw std::runtime_error("Motif composer exceeded its audition pitch range");
      }
      for (unsigned frame = 0; frame < 64; ++frame) {
        const int magnitude = std::abs(int(voice.audio()));
        peak = std::max(peak, magnitude);
        if (magnitude >= 240) throw std::runtime_error("Motif audition clipped");
      }
    }
    if (voice.busy() || voice.audio() != 0 || parts != 1)
      throw std::runtime_error("Familiar song did not stop after its two-cell phrase");
    if (voice.phraseHasTrills() != hasTrills)
      throw std::runtime_error("Familiar phrase lost its trills");
    voice.trigger(ara::BirdVoice::TrillSong);
    if (!voice.busy() || !voice.phraseHasTrills())
      throw std::runtime_error("Motif voice could not restart with trills");
  }
  if (trilled < 200 || trilled > 260 || peak < 128)
    throw std::runtime_error("Motif audition lost its trill mix or gain");
  std::cout << "Passed 300 motif songs across three registers: completion after two cell passes, "
               "pitch range, unclipped output and restart; "
            << trilled << " trilled songs, peak " << peak << "/244\n";
}

void checkFreshSongs(bool variety = false, bool character = false) {
  ara::BirdVoice voice(20261206);
  voice.setMotifComposition(true);
  voice.setCallAccents(character);
  voice.setLivelyPhrasing(character);
  voice.setFreshSongPercent(variety ? 50 : 20);
  voice.setMotifRepeatPrevention(variety);
  voice.setRegisterChoices(11, 13, 15, 20, 60, 20);
  voice.setGainPercent(variety ? 430 : 350);
  voice.setNoisyOnsets(false);
  unsigned fresh = 0, repeatedFresh = 0;
  unsigned peak = 0, cells = 0;
  unsigned styles[4] = {};
  unsigned paces[3] = {};
  uint8_t previousPace = 255;
  uint8_t previousStyle = 255;
  uint8_t recent[3] = {255, 255, 255};
  const unsigned songs = variety ? 1000 : 500;
  for (unsigned song = 0; song < songs; ++song) {
    voice.triggerRandom();
    const bool single = voice.isFreshSong();
    fresh += single;
    if (character) {
      const uint8_t pace = voice.selectedPhrasing();
      if (pace >= 3 || pace == previousPace)
        throw std::runtime_error("Phrasing repeated across consecutive songs");
      ++paces[pace];
      previousPace = pace;
      const uint8_t style = voice.selectedAccentStyle();
      if (style >= 4 || style == previousStyle)
        throw std::runtime_error("Accent style repeated across consecutive songs");
      ++styles[style];
      previousStyle = style;
    }
    if (variety && !single && voice.selectedProfile() >= ara::BirdVoice::Song) {
      const uint8_t cell = voice.selectedMotif();
      if (cell >= (character ? 16 : 8) || cell == recent[0] || cell == recent[1] || cell == recent[2])
        throw std::runtime_error("Familiar motif repeated within three selections");
      cells |= 1u << cell;
      recent[2] = recent[1]; recent[1] = recent[0]; recent[0] = cell;
    }
    const bool familiar = !single && voice.selectedProfile() >= ara::BirdVoice::Song;
    const unsigned expected = familiar || (single && !voice.repeatsMelody()) ? 1 : 2;
    repeatedFresh += single && voice.repeatsMelody();
    if (voice.selectedRenditions() != expected)
      throw std::runtime_error("Wrong rendition count for composition choice");
    unsigned parts = 0;
    std::vector<std::array<uint16_t, 2>> phrases[2];
    for (unsigned tick = 0; voice.busy() && tick < 12 * 256; ++tick) {
      if (voice.currentRendition() > expected)
        throw std::runtime_error("Song exceeded its selected rendition count");
      const unsigned part = voice.currentRendition() - 1;
      parts |= 1u << (voice.currentRendition() - 1);
      voice.control();
      if (character && voice.selectedProfile() >= ara::BirdVoice::Song && voice.pitchWasLimited())
        throw std::runtime_error("Chirp accent reached the pitch limiter");
      if (single) phrases[part].push_back({{voice.targetFrequencyHz(), voice.targetLevelQ8()}});
      if (single && voice.targetLevelQ8() && (voice.pitchWasLimited()
          || voice.targetFrequencyHz() < 1800 || voice.targetFrequencyHz() > 6500))
        throw std::runtime_error("Fresh song exceeded its pitch range");
      for (unsigned frame = 0; frame < 64; ++frame) {
        const unsigned magnitude = std::abs(int(voice.audio()));
        peak = std::max(peak, magnitude);
        if (magnitude >= 240)
          throw std::runtime_error("Mixed song clipped");
      }
    }
    if (voice.busy() || voice.audio() != 0 || parts != (expected == 1 ? 1u : 3u))
      throw std::runtime_error("Mixed song did not finish its expected phrases cleanly");
    if (single && expected == 2) {
      for (auto &phrase : phrases)
        while (!phrase.empty() && phrase.back()[1] == 0) phrase.pop_back();
      if (phrases[0].empty() || phrases[0] != phrases[1])
        throw std::runtime_error("Fresh repeat changed pitch, timing, level or trills");
    }
  }
  if (fresh < (variety ? 430u : 70u) || fresh > (variety ? 570u : 130u))
    throw std::runtime_error("Fresh song selection differs from the configured mix");
  if (variety && cells != (character ? 65535u : 255u))
    throw std::runtime_error("Familiar repertoire lost a motif");
  if (character) {
    for (unsigned count : paces)
      if (count < 250 || count > 420)
        throw std::runtime_error("Phrasing did not exercise all three paces");
    std::cout << "Phrasing: relaxed=" << paces[0] << ", steady=" << paces[1]
              << ", brisk=" << paces[2] << '\n';
    for (unsigned count : styles)
      if (count < 150 || count > 350)
        throw std::runtime_error("Accent styles did not exercise the full range");
    std::cout << "Accent styles: plain=" << styles[0] << ", scoop=" << styles[1]
              << ", fall=" << styles[2] << ", pitch flick=" << styles[3] << '\n';
  }
  if (repeatedFresh * 100 < fresh * 45 || repeatedFresh * 100 > fresh * 75)
    throw std::runtime_error("Fresh repeat selection differs from sixty percent");
  std::cout << "Passed " << songs << " mixed songs: " << fresh << " fresh melodies, "
            << repeatedFresh << " repeated exactly; "
            << songs - fresh << " existing songs; peak " << peak << "/244; "
            << "completion, output and pitch checks passed"
            << (variety ? "; full familiar repertoire, no repeats within three selections" : "") << '\n';
}

void checkLongSongs() {
  ara::BirdVoice voice(20261229);
  voice.setMotifComposition(true);
  voice.setCallAccents(true);
  voice.setLivelyPhrasing(true);
  voice.setMotifRepeatPrevention(true);
  voice.setFreshSongPercent(50);
  voice.setLongSongPercent(10);
  voice.setRegisterChoices(11, 13, 15, 20, 60, 20);
  voice.setGainPercent(430);
  voice.setNoisyOnsets(false);
  unsigned longer = 0, peak = 0, shortest = 100000, longest = 0;
  for (unsigned song = 0; song < 1000; ++song) {
    voice.triggerRandom();
    const bool extended = voice.isLongSong();
    const auto pitch = voice.selectedRegister();
    unsigned ticks = 0;
    std::array<unsigned, 18> onsets = {};
    unsigned notes = 0;
    do {
      const unsigned syllable = voice.currentSyllable();
      voice.control();
      if (extended && voice.targetLevelQ8() && !onsets.at(syllable)) {
        onsets.at(syllable) = voice.targetFrequencyHz();
        notes = std::max(notes, syllable + 1);
      }
      if (voice.selectedRegister() != pitch || voice.targetFrequencyHz() > 7000)
        throw std::runtime_error("Long-song mix changed register or exceeded pitch limit");
      if (extended && (voice.selectedRenditions() != 1 || (voice.busy() && voice.currentRendition() != 1)))
        throw std::runtime_error("Long song repeated its complete melody");
      for (unsigned sample = 0; sample < 64; ++sample) {
        const unsigned level = std::abs(int(voice.audio()));
        peak = std::max(peak, level);
        if (level >= 240) throw std::runtime_error("Long-song mix reached limiter");
      }
      if (++ticks > 20 * 256) throw std::runtime_error("Long-song mix did not finish");
    } while (voice.busy());
    voice.control();
    for (unsigned sample = 0; sample < 64; ++sample) voice.audio();
    if (voice.audio()) throw std::runtime_error("Long-song mix did not return to silence");
    if (extended) {
      if (notes != 18) throw std::runtime_error("Extended melody must contain 18 notes");
      // A transposed replay still repeats its pitch intervals. Reject any
      // repeated five-note contour, allowing the deliberate two-note callback.
      for (unsigned a = 0; a + 5 <= notes; ++a) {
        if (!onsets[a]) throw std::runtime_error("Long-song check missed a note");
        for (unsigned b = a + 5; b + 5 <= notes; ++b) {
          bool same = true;
          for (unsigned n = 1; n < 5; ++n) {
            const int first = int(onsets[a + n]) - int(onsets[a + n - 1]);
            const int second = int(onsets[b + n]) - int(onsets[b + n - 1]);
            if (std::abs(first - second) > 40) same = false;
          }
          if (same) throw std::runtime_error("Long melody replayed a five-note contour");
        }
      }
      ++longer;
      shortest = std::min(shortest, ticks);
      longest = std::max(longest, ticks);
      if (ticks < 3 * 256) throw std::runtime_error("Long song too short");
    }
  }
  if (longer < 70 || longer > 130) throw std::runtime_error("Long-song selection outside expected range");
  std::cout << "Passed 1000 songs with " << longer << " long songs, duration "
            << shortest / 256.0 << " to " << longest / 256.0 << " seconds, peak " << peak << "/244\n";
}

void renderMelodySession(const std::string &directory, uint32_t seed, bool motifs = false,
                         bool mixed = false, bool variety = false, bool character = false, bool longSongs = false) {
  ara::BirdVoice voice(seed);
  voice.setMotifComposition(motifs);
  voice.setCallAccents(character);
  voice.setLivelyPhrasing(character);
  voice.setGainPercent(variety ? 430 : 350);
  voice.setMotifRepeatPrevention(variety);
  voice.setNoisyOnsets(false);
  voice.setRegisterChoices(11, 13, 15, 20, 60, 20);
  std::vector<int16_t> samples;
  unsigned frame = 0;
  auto step = [&]() {
    if (frame % 64 == 0) voice.control();
    const int sample = voice.audio();
    if (std::abs(sample) >= 240) throw std::runtime_error("Session reaches output limiter");
    samples.push_back(sample * 128);
    ++frame;
  };
  std::ofstream report(directory + (motifs ? "/motif-session.csv" : "/melody-session.csv"));
  report << "song,start_seconds,duration_seconds,profile,motif,register,max_rendition,seed,held_start_seconds,held_duration_seconds,repeats_melody,second_start_seconds,second_motif,min_hz,max_hz,composition,accent_style,phrasing\n";
  // Showcase the melodic repertoire; this order is illustrative, not a random-frequency sample.
  const ara::BirdVoice::Profile examples[] = {ara::BirdVoice::Song, ara::BirdVoice::TrillSong,
      ara::BirdVoice::Song, ara::BirdVoice::TrillSong, ara::BirdVoice::Song,
      ara::BirdVoice::Cascade, ara::BirdVoice::TrillSong, ara::BirdVoice::Song,
      ara::BirdVoice::TrillSong, ara::BirdVoice::Song};
  for (unsigned song = 0; song < 10; ++song) {
    const unsigned start = frame;
    // Choose demonstration positions; ten examples do not measure a probability.
    if (variety) voice.setFreshSongPercent(song % 2 ? 100 : 0);
    else if (mixed) voice.setFreshSongPercent(song == 2 || song == 7 ? 100 : 0);
    if (longSongs) voice.setLongSongPercent(song == 2 || song == 7 ? 100 : 0);
    voice.trigger(mixed && song == 7 ? ara::BirdVoice::TrillSong : examples[song]);
    const auto profile = voice.selectedProfile();
    const unsigned motif = voice.selectedMotif(), pitch = voice.selectedRegister();
    unsigned maximumRendition = 0;
    unsigned heldStart = 0, heldFrames = 0;
    unsigned secondStart = 0;
    unsigned minimumHz = 7000, maximumHz = 0;
    do {
      if (!secondStart && voice.currentRendition() == 2) secondStart = frame;
      if (voice.busy()) maximumRendition = std::max(maximumRendition, unsigned(voice.currentRendition()));
      step();
      if (frame % 64 == 1 && voice.targetLevelQ8()) {
        minimumHz = std::min(minimumHz, unsigned(voice.targetFrequencyHz()));
        maximumHz = std::max(maximumHz, unsigned(voice.targetFrequencyHz()));
      }
      if (voice.longNoteActive()) {
        if (!heldFrames) heldStart = frame - 1;
        ++heldFrames;
      }
      if (frame - start > (longSongs ? 20u : 12u) * 16384) throw std::runtime_error("Demo song did not finish");
    } while (voice.busy());
    if (maximumRendition > 2) throw std::runtime_error("Demo repeated a melody more than twice");
    report << song + 1 << ',' << double(start) / 16384 << ',' << double(frame - start) / 16384
           << ',' << int(profile) << ',' << motif << ',' << pitch << ',' << maximumRendition
           << ',' << seed << ',' << (heldFrames ? double(heldStart) / 16384 : -1)
           << ',' << double(heldFrames) / 16384 << ',' << voice.repeatsMelody()
           << ',' << (secondStart ? double(secondStart) / 16384 : -1) << ',' << unsigned(voice.selectedMotif())
           << ',' << minimumHz << ',' << maximumHz << ',' << (voice.isLongSong() ? "long" : voice.isFreshSong() ? "fresh" : "existing")
           << ',' << unsigned(voice.selectedAccentStyle()) << ',' << unsigned(voice.selectedPhrasing()) << '\n';
    if (song < 9) for (unsigned gap = 0; gap < 2 * 16384; ++gap) step();
  }
  for (unsigned tail = 0; tail < 16384; ++tail) step();
  if (voice.audio() != 0 || !report) throw std::runtime_error("Demo did not finish cleanly");
  wav(directory + (motifs ? "/ara-motif-session.wav" : "/ara-melody-session.wav"), samples);
  std::cout << "Rendered ten melody and trill examples, " << double(frame) / 16384 << " seconds\n";
}

int main(int argc, char **argv) {
  if (argc < 2 || argc > 4) return 2;
  const std::string directory = argv[1];
  const bool variations = argc == 3 && std::string(argv[2]) == "--variations";
  const bool songs = argc == 3 && std::string(argv[2]) == "--songs";
  const bool registers = argc == 3 && std::string(argv[2]) == "--registers";
  const bool session = argc >= 3 && std::string(argv[2]) == "--session";
  const bool motifs = argc >= 3 && std::string(argv[2]) == "--motifs";
  const bool mixed = argc >= 3 && std::string(argv[2]) == "--mixed";
  const bool variety = argc >= 3 && std::string(argv[2]) == "--variety";
  const bool character = argc >= 3 && std::string(argv[2]) == "--character";
  const bool longSongs = argc >= 3 && std::string(argv[2]) == "--long-songs";
  if (argc == 4 && !longSongs && !session && !motifs && !mixed && !variety && !character) return 2;
  if (longSongs) checkLongSongs();
  if (motifs || mixed || variety || character) checkMotifComposer();
  if (mixed) checkFreshSongs();
  if (variety || character) checkFreshSongs(true, character);
  if (session || motifs || mixed || variety || character || longSongs)
    renderMelodySession(directory, argc == 4 ? std::stoul(argv[3]) : 20261124,
                        motifs || mixed || variety || character || longSongs, mixed, variety || character || longSongs, character || longSongs, longSongs);
  else if (registers) renderRegisterPreviews(directory);
  else if (songs) renderSongPreviews(directory);
  else {
    constexpr uint32_t frames = 26 * 16384;
    std::vector<int16_t> samples(frames);
    if (!variations) {
      legacy::setup();
      for (sampleClock = 0; sampleClock < frames; ++sampleClock) {
        // Compress the minutes of silence for auditioning. Leave the song unchanged.
        if (sampleClock && sampleClock % (8 * 16384) == 0 && sampleClock < 24 * 16384)
          legacy::startNewSong(millis());
        if (sampleClock % 256 == 0) legacy::updateControl();
        samples[sampleClock] = legacy::updateAudio() * 256;
      }
      wav(directory + "/00-current-reference.wav", samples);
    }
    const char *originalNames[] = {"01-soft-whistles", "02-garden-calls", "03-lively-trills",
                           "04-soft-original-register"};
    const char *shapeNames[] = {"00-whistle-reference", "01-short-chirps", "02-liquid-calls",
                                "03-textured-chirps", "04-variable-register"};
    const char **names = variations ? shapeNames : originalNames;
    const ara::BirdVoice::Profile shapes[] = {ara::BirdVoice::Soft, ara::BirdVoice::Chirps,
        ara::BirdVoice::Liquid, ara::BirdVoice::Textured, ara::BirdVoice::Chirps};
    for (int profile = 0; profile < (variations ? 5 : 4); ++profile) {
      ara::BirdVoice voice(20261122, !variations && profile == 3 ? 1000 : 1888);
      if (variations && profile == 4) voice.setRegisterRange(8, 11);
      int peak = 0;
      uint64_t energy = 0;
      unsigned bouts = 0;
      for (uint32_t frame = 0; frame < frames; ++frame) {
        if (frame % (8 * 16384) == 0 && frame < 24 * 16384) {
          if (voice.busy()) throw std::runtime_error("Bout overlaps next audition slot");
          voice.trigger(variations ? shapes[profile] : ara::BirdVoice::Profile(profile % 3));
          if (variations && profile == 4)
            std::cout << "Variable song " << bouts + 1 << ": +" << int(voice.selectedRegister()) << " semitones\n";
          ++bouts;
        }
        if (frame % 64 == 0) voice.control();
        const int value = voice.audio();
        peak = std::max(peak, std::abs(value));
        energy += value * value;
        samples[frame] = value * 256;
        if (frame > 25 * 16384 && value != 0) throw std::runtime_error("Voice did not settle to silence");
      }
      if (peak == 0 || peak > 64 || energy == 0 || bouts != 3)
        throw std::runtime_error("Unexpected output level");
      wav(directory + "/" + names[profile] + ".wav", samples);
      std::cout << names[profile] << ": peak " << peak << "/128, three bouts, silent tail\n";
    }
  }
  // Exercise phrase completion and silence over more than the audition seeds.
  unsigned registersSeen = 0;
  for (uint32_t seed = 1; seed <= 100; ++seed) {
    for (int profile = 0; profile < ara::BirdVoice::ProfileCount; ++profile) {
      for (unsigned variable = 0; variable < 2; ++variable) {
        ara::BirdVoice voice(seed);
        if (variable) voice.setRegisterRange(8, 11);
        voice.trigger(ara::BirdVoice::Profile(profile));
        const uint8_t selected = voice.selectedRegister();
        if (variable) {
          if (selected < 8 || selected > 11) throw std::runtime_error("Register out of range");
          registersSeen |= 1u << (selected - 8);
        }
        const unsigned limit = profile >= ara::BirdVoice::Song ? 12 : 6;
        for (unsigned tick = 0; tick < limit * 256; ++tick) {
          voice.control();
          if (voice.busy() && voice.currentRendition() > 2)
            throw std::runtime_error("A melody repeated more than twice");
          if (voice.selectedRegister() != selected)
            throw std::runtime_error("Register changed during a song");
          for (unsigned frame = 0; frame < 64; ++frame) {
            if (std::abs(int(voice.audio())) > 64)
              throw std::runtime_error("Output exceeded expected headroom");
          }
        }
        if (voice.busy() || voice.audio() != 0)
          throw std::runtime_error("Phrase exceeded its duration limit or left nonzero output");
        voice.trigger(ara::BirdVoice::Profile(profile));
        if (!voice.busy()) throw std::runtime_error("Voice could not restart");
      }
    }
  }
  if (registersSeen != 15) throw std::runtime_error("Did not exercise all four registers");
  std::cout << "Passed completion, restart, register and output-range checks for 1800 phrases\n";
  ara::BirdVoice mixedVoice(20261122);
  mixedVoice.setGainPercent(350);
  mixedVoice.setNoisyOnsets(false);
  mixedVoice.setRegisterChoices(11, 13, 15, 20, 60, 20);
  unsigned profilesSeen = 0;
  uint8_t recentMotifs[3] = {255, 255, 255};
  uint64_t motifsSeen = 0;
  unsigned registerCounts[3] = {}, limitedTicks = 0, activeTicks = 0;
  int mixedPeak = 0;
  unsigned longerSongs = 0, melodicSongs = 0, songsWithHeldNotes = 0, heldOpenings = 0;
  for (unsigned song = 0; song < 200; ++song) {
    mixedVoice.triggerRandom();
    unsigned heldUpdates = 0, heldEvents = 0;
    bool heldPreviously = false;
    const unsigned expectedHeldTicks = mixedVoice.longNoteTicks();
    unsigned totalHeldTicks = expectedHeldTicks * (mixedVoice.repeatsMelody() ? 2 : 1);
    unsigned totalHeldEvents = expectedHeldTicks ? (mixedVoice.repeatsMelody() ? 2 : 1) : 0;
    const bool expectedOpening = mixedVoice.startsWithLongNote();
    if (expectedOpening) ++heldOpenings;
    if (expectedHeldTicks) ++songsWithHeldNotes;
    const auto profile = mixedVoice.selectedProfile();
    uint8_t motif = mixedVoice.selectedMotif();
    if (profile >= ara::BirdVoice::Song) {
      if (motif >= 48 || motif == recentMotifs[0] || motif == recentMotifs[1] || motif == recentMotifs[2])
        throw std::runtime_error("Song contour repeated or was outside the repertoire");
      recentMotifs[2] = recentMotifs[1]; recentMotifs[1] = recentMotifs[0]; recentMotifs[0] = motif;
      motifsSeen |= uint64_t(1) << motif;
    }
    const uint8_t selected = mixedVoice.selectedRegister();
    const int registerIndex = selected == 11 ? 0 : selected == 13 ? 1 : selected == 15 ? 2 : -1;
    if (registerIndex < 0) throw std::runtime_error("Weighted choice selected an unexpected register");
    ++registerCounts[registerIndex];
    if (profile >= ara::BirdVoice::ProfileCount) throw std::runtime_error("Invalid random profile");
    if (profile >= ara::BirdVoice::Song) ++longerSongs;
    if (profile == ara::BirdVoice::Song || profile == ara::BirdVoice::TrillSong) ++melodicSongs;
    profilesSeen |= 1u << profile;
    // A second request during a song must leave its voice and register alone.
    mixedVoice.triggerRandom();
    for (unsigned tick = 0; tick < 12 * 256; ++tick) {
      mixedVoice.control();
      if (tick == 0 && mixedVoice.longNoteActive() != expectedOpening)
        throw std::runtime_error("Held-note opening did not match the selected phrase");
      if (mixedVoice.longNoteActive()) {
        if (std::abs(int(mixedVoice.targetFrequencyHz()) - int(mixedVoice.longNoteAnchorHz())) > 30)
          throw std::runtime_error("Held note drifted too far from its neighbouring note");
        ++heldUpdates;
        if (!heldPreviously) ++heldEvents;
      }
      heldPreviously = mixedVoice.longNoteActive();
      if (mixedVoice.busy() && mixedVoice.currentRendition() > 2)
        throw std::runtime_error("Random melody repeated more than twice");
      if (mixedVoice.busy()) ++activeTicks;
      if (mixedVoice.pitchWasLimited()) ++limitedTicks;
      if (mixedVoice.targetFrequencyHz() > 7000) throw std::runtime_error("Pitch exceeds frequency limit");
      if (mixedVoice.selectedMotif() != motif) {
        if (mixedVoice.repeatsMelody() || mixedVoice.currentRendition() != 2)
          throw std::runtime_error("Melody changed outside the new second phrase");
        motif = mixedVoice.selectedMotif();
        if (motif >= 48 || motif == recentMotifs[0] || motif == recentMotifs[1] || motif == recentMotifs[2])
          throw std::runtime_error("Second melody reused a recent contour");
        recentMotifs[2] = recentMotifs[1]; recentMotifs[1] = recentMotifs[0]; recentMotifs[0] = motif;
        totalHeldTicks += mixedVoice.longNoteTicks();
        totalHeldEvents += mixedVoice.longNoteTicks() ? 1 : 0;
      }
      if (mixedVoice.selectedProfile() != profile || mixedVoice.selectedRegister() != selected)
        throw std::runtime_error("Voice or register changed within a song");
      for (unsigned frame = 0; frame < 64; ++frame) {
        const int output = std::abs(int(mixedVoice.audio()));
        mixedPeak = std::max(mixedPeak, output);
        if (output > 240)
          throw std::runtime_error("Mixed voice exceeded output headroom");
      }
    }
    if (mixedVoice.busy() || mixedVoice.audio() != 0)
      throw std::runtime_error("Mixed voice did not finish cleanly");
    if (heldUpdates != totalHeldTicks || heldEvents != totalHeldEvents)
      throw std::runtime_error("Held gestures did not match the selected repeat or new melody");
    if (expectedHeldTicks && (expectedHeldTicks < 88 || expectedHeldTicks > 120))
      throw std::runtime_error("Held note duration is outside its intended range");
  }
  const unsigned songProfiles = (1u << ara::BirdVoice::Song) | (1u << ara::BirdVoice::TrillSong) | (1u << ara::BirdVoice::Cascade);
  if ((profilesSeen & songProfiles) != songProfiles)
    throw std::runtime_error("Random selection did not exercise each longer-song profile");
  unsigned motifCount = 0;
  for (unsigned i = 0; i < 48; ++i) if (motifsSeen & (uint64_t(1) << i)) ++motifCount;
  if (motifCount < 36) throw std::runtime_error("Random songs used too little of the contour repertoire");
  if (longerSongs < 180 || melodicSongs < 160 || 200 - longerSongs > 15)
    throw std::runtime_error("Random selection did not favour melodies and trills");
  if (mixedPeak <= 127) throw std::runtime_error("High gain never used the wider PWM range");
  if (songsWithHeldNotes < 30 || songsWithHeldNotes > 80)
    throw std::runtime_error("Held notes are not occasional");
  if (heldOpenings < 5 || heldOpenings > 35 || heldOpenings >= songsWithHeldNotes)
    throw std::runtime_error("Held-note placement lacks a mix of openings and later notes");
  std::cout << "Passed 200 random songs at 350% gain: " << melodicSongs << " melody/trill, "
            << 200 - longerSongs << " shorter calls, " << motifCount << " contours, peak " << mixedPeak << "/244\n";
  std::cout << songsWithHeldNotes << "/200 songs began with a phrase containing a held gesture; "
            << heldOpenings << " opened with it\n";
  std::cout << "Weighted registers: +11=" << registerCounts[0] << ", +13=" << registerCounts[1]
            << ", +15=" << registerCounts[2] << "; pitch limit used on " << limitedTicks
            << "/" << activeTicks << " active control ticks\n";
  unsigned choices[3] = {};
  unsigned favouriteContours = 0, plainSongs = 0;
  for (unsigned seed = 1; seed <= 5000; ++seed) {
    ara::BirdVoice voice(seed);
    voice.setRegisterChoices(11, 13, 15, 20, 60, 20);
    voice.trigger(ara::BirdVoice::Song);
    const unsigned motif = voice.selectedMotif();
    if (motif == 44 || motif == 38 || motif == 27) ++favouriteContours;
    const unsigned selected = voice.selectedRegister();
    if (selected == 11) ++choices[0];
    else if (selected == 13) ++choices[1];
    else if (selected == 15) ++choices[2];
    else throw std::runtime_error("Register choice is outside the requested set");
    ara::BirdVoice randomVoice(seed);
    randomVoice.triggerRandom();
    plainSongs += randomVoice.selectedProfile() == ara::BirdVoice::Song;
  }
  if (choices[0] < 850 || choices[0] > 1150 || choices[1] < 2850 || choices[1] > 3150
      || choices[2] < 850 || choices[2] > 1150)
    throw std::runtime_error("Weighted register distribution is outside its expected range");
  std::cout << "5000 register choices: " << choices[0] << ", " << choices[1] << ", " << choices[2] << "\n";
  if (favouriteContours < 1550 || favouriteContours > 1950 || plainSongs < 3100 || plainSongs > 3400)
    throw std::runtime_error("Favourite contours or Song voice did not receive their intended weight");
  std::cout << "5000 choices: " << favouriteContours << " favourite Song contours; "
            << plainSongs << " Song voices in random selection\n";
  for (auto profile : {ara::BirdVoice::Song, ara::BirdVoice::TrillSong, ara::BirdVoice::Cascade}) {
    unsigned trilledPhrases = 0;
    for (unsigned seed = 1; seed <= 5000; ++seed) {
      ara::BirdVoice voice(seed);
      voice.trigger(profile);
      trilledPhrases += voice.phraseHasTrills();
    }
    if (trilledPhrases < 1400 || trilledPhrases > 1850)
      throw std::runtime_error("Trills are not occasional in a melodic profile");
    std::cout << "Profile " << int(profile) << ": " << trilledPhrases << "/5000 phrases include trills\n";
  }
  unsigned repeats = 0;
  for (unsigned seed = 1; seed <= 5000; ++seed) {
    ara::BirdVoice voice(seed);
    voice.trigger(ara::BirdVoice::Song);
    repeats += voice.repeatsMelody();
  }
  if (repeats < 2850 || repeats > 3150)
    throw std::runtime_error("Repeat probability differs from the requested 60 percent");
  for (unsigned seed = 1; seed <= 200; ++seed) {
    for (unsigned profile = 0; profile < ara::BirdVoice::ProfileCount; ++profile) {
      ara::BirdVoice voice(seed);
      voice.trigger(static_cast<ara::BirdVoice::Profile>(profile));
      const bool repeat = voice.repeatsMelody();
      const unsigned firstMotif = voice.selectedMotif();
      std::vector<std::array<uint16_t, 3>> phrases[2];
      for (unsigned tick = 0; voice.busy() && tick < 12 * 256; ++tick) {
        const unsigned rendition = voice.currentRendition();
        voice.control();
        phrases[rendition - 1].push_back({{voice.targetFrequencyHz(), voice.targetLevelQ8(), voice.longNoteActive()}});
        for (unsigned frame = 0; frame < 64; ++frame) voice.audio();
      }
      if (voice.busy()) throw std::runtime_error("Pair exceeded its duration limit");
      // The breath between phrases is longer than the final silent tail.
      for (auto &phrase : phrases)
        while (!phrase.empty() && phrase.back()[1] == 0) phrase.pop_back();
      if (phrases[0].empty() || phrases[1].empty())
        throw std::runtime_error("Missing rendition in melody pair");
      if (repeat && phrases[0] != phrases[1])
        throw std::runtime_error("Repeat changed pitch, timing, level or held gestures");
      if (!repeat && (phrases[0] == phrases[1]
          || (profile >= ara::BirdVoice::Song && firstMotif == voice.selectedMotif())))
        throw std::runtime_error("New second melody duplicated the first");
    }
  }
  std::cout << "Passed 1800 melody-pair comparisons; " << repeats << "/5000 choices repeated exactly\n";
  ara::BirdVoice centredVoice(20261202);
  centredVoice.setRegisterChoices(11, 13, 15, 20, 60, 20);
  unsigned phrases = 0, entirelyHigh = 0, nearCentre = 0, pitchUpdates = 0, highestTarget = 0;
  uint64_t pitchSum = 0;
  for (unsigned song = 0; song < 500; ++song) {
    centredVoice.triggerRandom();
    const bool melodic = centredVoice.selectedProfile() >= ara::BirdVoice::Song;
    unsigned minima[2] = {7000, 7000}, counts[2] = {};
    for (unsigned tick = 0; centredVoice.busy() && tick < 12 * 256; ++tick) {
      const unsigned part = centredVoice.currentRendition() - 1;
      centredVoice.control();
      if (melodic && centredVoice.targetLevelQ8()) {
        const unsigned hz = centredVoice.targetFrequencyHz();
        minima[part] = std::min(minima[part], hz);
        ++counts[part];
        pitchSum += hz;
        ++pitchUpdates;
        nearCentre += hz >= 3200 && hz <= 4400;
        highestTarget = std::max(highestTarget, hz);
      }
      for (unsigned frame = 0; frame < 64; ++frame) centredVoice.audio();
    }
    if (centredVoice.busy()) throw std::runtime_error("Pitch review song did not finish");
    if (melodic) for (unsigned part = 0; part < 2; ++part) {
      if (!counts[part]) throw std::runtime_error("Pitch review missed a phrase");
      ++phrases;
      entirelyHigh += minima[part] > 4000;
    }
  }
  const unsigned meanPitch = pitchSum / pitchUpdates;
  if (meanPitch < 3500 || meanPitch > 4000 || entirelyHigh * 10 > phrases
      || nearCentre * 100 < pitchUpdates * 60 || highestTarget < 5000)
    throw std::runtime_error("Melodies lost their lower centre or higher accents");
  std::cout << "Pitch review: mean " << meanPitch << " Hz, " << entirelyHigh << "/" << phrases
            << " phrases entirely above 4 kHz; " << 100.0 * nearCentre / pitchUpdates
            << "% of active targets between 3.2 and 4.4 kHz\n";
  // Requests beyond the gain limit must clamp, rather than wrap at 8 bits.
  for (int profile = 0; profile < ara::BirdVoice::ProfileCount; ++profile) {
    ara::BirdVoice maximum(20261122), excessive(20261122);
    maximum.setGainPercent(500);
    excessive.setGainPercent(65535);
    maximum.trigger(static_cast<ara::BirdVoice::Profile>(profile));
    excessive.trigger(static_cast<ara::BirdVoice::Profile>(profile));
    for (unsigned frame = 0; frame < 12 * 16384; ++frame) {
      if (frame % 64 == 0) { maximum.control(); excessive.control(); }
      const int sample = maximum.audio();
      if (sample != excessive.audio() || std::abs(sample) > 240)
        throw std::runtime_error("Gain limit wrapped or exceeded the Uno PWM range");
    }
  }
  // Turning off experimental noise must affect Textured, but not the pure voices.
  for (const auto profile : {ara::BirdVoice::Soft, ara::BirdVoice::Textured}) {
    ara::BirdVoice original(20261122), clean(20261122);
    clean.setNoisyOnsets(false);
    original.trigger(profile);
    clean.trigger(profile);
    bool different = false;
    for (unsigned frame = 0; frame < 6 * 16384; ++frame) {
      if (frame % 64 == 0) { original.control(); clean.control(); }
      if (original.audio() != clean.audio()) different = true;
    }
    if (different != (profile == ara::BirdVoice::Textured))
      throw std::runtime_error("Noisy onset switch affected the wrong voice");
  }
}
