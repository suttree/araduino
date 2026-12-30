# Birdsong voice experiment

This sketch experiments with shaped whistles and repeated calls on the existing Uno hardware. The working sketch at `../araduino/araduino.ino` remains separate.

## More melodic extended songs

The 18-note songs now use five related pitches and four composed contours. Each contour has an opening, a middle that develops the idea and a two-note return near the end. A shared rhythm uses short and longer notes. The pitch gestures are smaller so the main notes remain audible between trills. Each song chooses its pitch centre, pace and ornaments. Consecutive extended songs use different contours.

The [47-second demo reel](../../output/birdsong-melodic-18-notes-20261229/ara-motif-session-dab4d12e665d.mp3) includes extended songs at 0:07 and 0:34, lasting 5.47 and 4.86 seconds. The 10% selection chance, shorter songs, gain and singing schedule retain their existing settings.

```sh
python3 tools/audio/render.py --long-songs --seed 2026122903 --output output/birdsong-melodic-18-notes-20261229
```

The sanitizer check of 1000 songs selected 91 extended melodies, each with 18 notes, lasting 4.41 to 6.97 seconds. Repeated-contour, completion, silence, register, pitch and output checks passed, with a peak of 236 PWM units. Existing familiar and fresh song checks passed. With extended songs disabled, the previous 22 December audition still reproduces byte for byte.

The Uno build passed with 12342 bytes of flash and 1081 bytes of static RAM, leaving 967 bytes for local variables. This revision has not been uploaded to Ara.

## Shorter extended melodies, 18 notes

Extended melodies now contain 18 notes, previously 24. Breaths divide the melody into phrases of five, seven and six notes. The two-note callback moves to notes 13 and 14, followed by four closing notes. Trills and accents move to fit the shorter melody. The 10% selection chance, shorter songs, gain and singing schedule retain their existing settings.

The [46-second demo reel](../../output/birdsong-18-notes-20261229/ara-motif-session-6b89ad4faa82.mp3) includes extended melodies at 0:07 and 0:30, lasting 6.18 and 4.89 seconds.

```sh
python3 tools/audio/render.py --long-songs --seed 2026122902 --output output/birdsong-18-notes-20261229
```

The sanitizer check of 1000 songs selected 107 extended melodies, each with exactly 18 notes, lasting 4.53 to 7.09 seconds. The repeated-contour, completion, silence, register, pitch and output checks passed, with a peak of 236 PWM units. Existing engine checks also passed.

The Uno build passed with 12568 bytes of flash and 1080 bytes of static RAM, leaving 968 bytes for local variables. This version was uploaded to Ara through `/dev/cu.usbserial-10`. avrdude verified all 12568 bytes by flash readback. Physical listening to this upload remains unconfirmed.

## Extended melodies with less repetition, 29 December

Longer songs now use a continuous 24-note melody. Each note continues from the preceding pitch, with fresh intervals, rhythm and gestures. Brief breaths divide the melody into phrases of seven, nine and eight notes. Only two notes recall the opening near the end. The melody then continues into a lower finish. Trills occur at different positions across the melody.

The [49-second demo reel](../../output/birdsong-extended-melodies-20261229/ara-motif-session-8369f4340379.mp3) includes longer songs at 0:07 and 0:31, lasting 8.1 and 6.3 seconds. Two of the ten examples are longer songs for comparison. Their normal selection chance remains 10% per song. The singing schedule, gain and shorter songs retain their existing settings.

```sh
python3 tools/audio/render.py --long-songs --seed 2026122902 --output output/birdsong-extended-melodies-20261229
```

A sanitizer check of 1000 songs selected 88 longer melodies, lasting 5.77 to 9.51 seconds. The check rejects repeated five-note pitch contours, including transposed copies. It passes with this composer and rejects the preceding composer. Completion, silence, register, pitch and output checks passed, with a peak of 236 PWM units. Existing familiar and fresh song checks passed. The previous 22 December audition still reproduces byte for byte with longer songs disabled.

The Uno build passed with 12572 bytes of flash and 1158 bytes of static RAM, leaving 890 bytes for local variables. This revision has not been uploaded to Ara.

## Occasional longer melody test, 29 December

Each song has a 10% chance of using a longer melody. The longer melody develops a generated phrase over three sections. The middle section changes alternating pitches and reverses the bends. The final section settles lower, with longer notes and a quieter finish. Short breaths separate the sections. Trills and the current voice remain in use.

The other 90% of songs retain the current familiar and fresh melody mix. The singing chance stays at 65% per attempt, with waits of 4 to 10 minutes and 430% gain. Set `setLongSongPercent(0)` to disable this test.

The [53-second demo reel](../../output/birdsong-long-songs-20261229/ara-motif-session-fd71df43de93.mp3) includes two longer songs at 0:08 and 0:38. They last 7.72 and 7.19 seconds. The reel deliberately includes two longer songs among ten examples so both can be heard without waiting through normal intervals. The adjacent CSV records the exact starts and durations.

```sh
python3 tools/audio/render.py --long-songs --seed 20261229 --output output/birdsong-long-songs-20261229
```

A sanitizer check of 1000 songs selected 95 longer melodies, lasting 4.57 to 9.07 seconds. All songs completed, returned to silence, kept their selected register and stayed below the output limiter. Peak output was 236 PWM units. Existing familiar and fresh melody checks passed. With longer melodies disabled, the previous 22 December audition was reproduced byte for byte.

The Uno build passed with 11922 bytes of flash and 1158 bytes of static RAM, leaving 890 bytes for local variables. Firmware from commit `bd35d5e` was uploaded to Ara through `/dev/cu.usbserial-10`. avrdude verified all 11922 bytes by flash readback. Physical listening to this upload remains unconfirmed. The reel uses the shared firmware synthesizer and does not reproduce the physical speaker or enclosure.

## Singing chance reduced to 65%

Each attempt now has a 65% chance of singing, previously 70%. Waits remain uniformly distributed between 4 and 10 minutes. The expected gap between songs increases from 10 to approximately 10.77 minutes, about 46 seconds longer. This produces approximately 7% fewer songs over time. Skipped attempts can produce longer gaps. Startup singing and song generation are unchanged.

The Uno-compatible build passed, using 11900 bytes of flash and 948 bytes of static RAM. Firmware from commit `8ae9153` was uploaded to Ara through `/dev/cu.usbserial-110`. avrdude verified all 11900 bytes by flash readback. Physical listening to this upload remains unconfirmed.

## Another small reduction in singing

Each attempt now has a 70% chance of singing, previously 75%. Waits remain uniformly distributed between 4 and 10 minutes. The expected gap between songs increases from approximately 9.33 to 10 minutes, about 40 seconds longer. This produces approximately 7% fewer songs over time. Skipped attempts can produce longer gaps. Startup singing and song generation are unchanged.

The Uno-compatible build passed, using 11900 bytes of flash and 948 bytes of static RAM. Firmware from commit `82b1c13` was uploaded to Ara through `/dev/cu.usbserial-110`. avrdude verified all 11900 bytes by flash readback. Physical listening to this upload remains unconfirmed.

## Slightly less frequent singing

Each attempt now has a 75% chance of singing, previously 80%. Waits remain uniformly distributed between 4 and 10 minutes. The expected gap between songs increases from 8.75 to approximately 9.33 minutes, about 35 seconds longer. This produces approximately 6% fewer songs over time. Skipped attempts can produce longer gaps. Startup singing and song generation are unchanged.

The Uno-compatible build passed, using 11900 bytes of flash and 948 bytes of static RAM. Firmware from commit `60b296a` was uploaded to Ara through `/dev/cu.usbserial-110`. avrdude verified all 11900 bytes by flash readback. Physical listening to this upload remains unconfirmed.

## Stop familiar melodies after two passes, 22 December

A familiar song already sings its short cell twice within its opening phrase. Previously, a related answering phrase played the pair again, producing four similar passes. Familiar songs now stop after the opening pair. The second pass retains its existing accent and small pitch change at the end.

Fresh melodies retain their 60% chance of two identical renditions and 40% chance of one. The varied phrasing, trills, pitch registers, 430% gain and 80% singing chance every 4 to 10 minutes remain in use.

The [38-second audition](../../output/birdsong-two-passes-20261222/ara-motif-session-97fe87833571.mp3) alternates shortened familiar songs and fresh melodies. Its adjacent CSV records one rendition for each familiar song, containing its two cell passes.

```sh
python3 tools/audio/render.py --character --seed 20261222 --output output/birdsong-two-passes-20261222
```

The 300-song familiar-composer check confirms completion after the opening pair, pitch range, trills, return to silence and restart. The 1000-song mixed check passed with 484 fresh melodies, including 304 exact repeats, all sixteen familiar cells and all three paces. Existing regression checks passed with address and undefined-behavior sanitizers. Output peaked at 236 PWM units, below the 240-unit limiter. The Uno build uses 11900 bytes of flash and 948 bytes of static RAM. Firmware from commit `18d397c` was uploaded to Ara on 22 December 2026 through `/dev/cu.usbserial-110`. avrdude verified all 11900 bytes by flash readback. Physical listening to this upload and runtime timing remain unconfirmed.

## More life and more frequent singing, 22 December

Songs now alternate randomly among relaxed, steady and brisk phrasing. Note durations use 112%, 100% or 88% of their previous lengths, with small changes to the gaps between notes. Consecutive songs cannot choose the same pace. Familiar cells retain their repeated rhythm, and fresh repeats preserve their notes, timing, accents and trills exactly. The 50/50 composition mix, sixteen familiar cells, four accent styles, pitch registers and 430% gain remain in use.

Each singing attempt now has an 80% chance of singing, previously 75%. Each wait is drawn uniformly between 4 and 10 minutes, previously 5 and 12 minutes. The expected gap between songs is approximately 8.75 minutes, previously 11.33 minutes. Skipped attempts can produce longer gaps. Ara still sings once on startup.

The [47-second audition](../../output/birdsong-life-20261222/ara-motif-session-21ab52910cea.mp3) alternates familiar and fresh songs with shortened silences. The adjacent CSV records `phrasing` as 0 for relaxed, 1 for steady and 2 for brisk. This demonstrates the song choices rather than their probabilities or real singing schedule.

```sh
python3 tools/audio/render.py --character --seed 20261222 --output output/birdsong-life-20261222
```

The 1000-song check selected 319 relaxed, 341 steady and 340 brisk songs without consecutive pace repetition. All sixteen familiar cells and four accent styles appeared. It generated 530 fresh melodies, including 337 exact repeats. Completion, pitch, output range and return to silence checks passed, alongside the existing regressions with address and undefined-behavior sanitizers. Output peaked at 236 PWM units, below the 240-unit limiter. The AVR audio function still has no division helpers.

The Uno build uses 12010 bytes of flash and 948 bytes of static RAM. Firmware from commit `2da9364` was uploaded to Ara on 22 December 2026 through `/dev/cu.usbserial-10`. avrdude verified all 12010 bytes by flash readback. Physical listening to this upload and runtime timing remain unconfirmed.

## More call variety and a 75% singing chance

Each song chooses among plain notes, upward scoops, falling chirps and short two-pitch flicks. The same choice cannot follow itself on consecutive songs. Plain songs give the accents a break. The three accent choices keep the brief second tone from the preceding audition. Trills retain their current sound and placement; fresh repeats preserve the selected accents exactly.

The familiar repertoire now has sixteen cells, previously eight. Selection still excludes the last three familiar cells. Fresh melodies continue to generate their own notes. The 50/50 composition mix, 60% fresh-repeat chance, registers and 430% gain are unchanged.

The singing chance rises from 50% to 75% at each attempt. Waits remain uniformly distributed between 5 and 12 minutes. This brings the average gap between songs to approximately 11.3 minutes, previously 17 minutes. Skipped attempts can still produce longer gaps. Ara still sings once on startup.

The [44-second audition](../../output/birdsong-varied-calls/ara-motif-session-52efc5202fb1.mp3) includes all four choices. Examples start with plain notes at 0:00, falling chirps at 0:04.8, pitch flicks at 0:09.5 and upward scoops at 0:15.4. The adjacent CSV records each choice as `accent_style`, with 0 for plain, 1 for scoop, 2 for fall and 3 for flick. The reel illustrates alternating familiar and fresh songs and shortens the silence between them.

```sh
python3 tools/audio/render.py --character --seed 20261212 --output output/birdsong-varied-calls
```

The 1000-song check selected 238 plain, 245 scoop, 261 fall and 256 flick choices, with no consecutive repetition. All sixteen familiar cells appeared without repeating within three selections. It generated 485 fresh melodies, including 311 exact repeats. Completion, pitch, output range and return to silence checks passed, as did the existing regressions with address and undefined-behavior sanitizers. Output peaked at 236 PWM units, below the 240-unit output limiter. The Uno-compatible build uses 11798 bytes of flash and 945 bytes of static RAM. Firmware from commit `6edf44d` was uploaded to Ara through `/dev/cu.usbserial-10`. avrdude verified all 11798 bytes by flash readback. Physical listening to this upload remains unconfirmed.

## Brief call accents audition

The owner likes the current songs but misses the character of Ara's earlier sound-effect-like calls. This revision adds a short chirp accent to one non-trilled note in each fresh phrase and one note in the returning cell of each familiar phrase. The familiar opening cell keeps its current shape. Accents rise quickly and fall, last approximately 55 to 78 milliseconds before any answer-ending extension, and have a faster attack and release. A second tone at three quarters of the main frequency contributes 6.25% of the accent's waveform mix. Other notes retain the current voice. Trills are never replaced with accents.

The [14-second comparison](../../output/birdsong-call-accents/ara-call-accent-comparison-2e7d969ef877.mp3) plays two matched pairs: current familiar song, revised familiar song, current fresh song, revised fresh song. The revised examples begin at approximately 0:02.5 and 0:09.9. The files use the same seed and output scale, without normalization. The [full 42-second audition](../../output/birdsong-call-accents/ara-motif-session-ccdbdad626ac.mp3) has ten examples. The adjacent CSV files record song details and comparison starts.

```sh
python3 tools/audio/render.py --character --seed 20261212
```

`setCallAccents(true)` enables the change in the sketch. With it disabled, `--variety --seed 20261212` reproduces the saved current-version MP3. The melody selection, 50/50 mix, 60% fresh-repeat chance, trill choices, register choices, 430% gain and 5 to 12 minute attempt waits are unchanged. The new accents use existing random choices, so paired seeds retain the same melodies and ornaments.

The 1000-song check passed with 498 fresh melodies, including 298 exact repeats, all eight familiar cells, and no recent familiar-cell repetition. Repeated fresh phrases retain identical pitch and level targets, including their accents and trills. No melodic pitch target reached the limiter. Output peaked at 236 PWM units, below the 240-unit output limiter. Existing regression checks passed with address and undefined-behavior sanitizers. The Uno-compatible build uses 11506 bytes of flash and 943 bytes of static RAM. This audition has not been uploaded. Physical listening and runtime timing on Ara remain untested for this revision.

## More frequent singing, 16 December

Ara now draws a fresh wait uniformly between 5 and 12 minutes before each attempt to sing, previously 9 to 20 minutes. Each attempt still has a 50% chance of singing. The average gap between songs is approximately 17 minutes, previously 29 minutes. Skipped attempts can make the gap longer than 12 minutes. She still sings once on startup.

The melody generators, 50/50 composition mix, fresh-melody repeat choices, register choices and 430% gain are unchanged. The Uno-compatible build passed, using 11392 bytes of flash and 934 bytes of static RAM. Firmware from commit `4d49094` was uploaded to Ara's revision A PCB on 16 December 2026 through `/dev/cu.usbserial-110`. avrdude verified all 11392 bytes by flash readback. Physical listening to this upload remains unconfirmed.

## Fresh melody repeats and another volume increase, 12 December

Fresh melodies now have a 60% chance of playing twice and a 40% chance of playing once. A second rendition reuses the same generated notes, timing, pitch bends and trills after a short breath. It does not compose an answer or add a third rendition. The current 50/50 composition mix, familiar-motif repeat prevention, register choices and singing schedule are unchanged.

Gain rises from 390% to 430%, approximately 0.85 dB. At this higher gain, the occasional older calls have their syllable levels capped at 112, matching the maximum level of the melodic voices. This prevents those already louder calls from clipping while raising the main melodies. The 1000-song check peaked at 236 PWM units, below the 240-unit output limiter. Physical loudness still needs listening on Ara.

The [43-second audition](../../output/birdsong-repeat-volume-20261212/ara-motif-session-a5ff54937d78.mp3) alternates familiar and fresh songs. Fresh melodies at approximately 0:13.1 and 0:31.2 repeat exactly; the other three fresh examples play once. These examples illustrate both choices rather than measure the probability. The CSV records each repeat choice and second-rendition start.

```sh
python3 tools/audio/render.py --variety --seed 20261212 --output output/birdsong-repeat-volume-20261212
```

The 1000-song check selected 498 fresh melodies, of which 298 repeated, approximately 60%. Repeated phrases matched at every control update for pitch, level and timing, including trill modulation. Completion, pitch, output range, familiar-motif history and return to silence checks passed. The existing motif and engine checks also passed with address and undefined-behavior sanitizers. The Uno-compatible build uses 11392 bytes of flash and 934 bytes of static RAM. Firmware from commit `4b1f2ee` was uploaded to Ara's revision A PCB on 12 December 2026 through `/dev/cu.usbserial-110`. avrdude verified all 11392 bytes by flash readback. Physical listening to this upload remains unconfirmed.

## More variety and a small volume increase, 9 December

Firmware from commit `b6a0bd9` was uploaded to the first revision A PCB on 9 December 2026 through `/dev/cu.usbserial-110`. avrdude verified all 11322 bytes by flash readback. This installs 390% gain, a 50/50 composition mix and familiar-motif repeat prevention. Physical listening to this upload remains unconfirmed. The owner previously confirmed birdsong from this PCB on 7 December, followed by a verified USB-C upload of the preceding 11192-byte firmware.

The new sketch gives each song a 50% chance of using the existing free-form generator, up from 20%. These songs contain one phrase without a copied cell or answer. The other half retains the familiar motif composer, including its repeated cells, related answers and trills. `setMotifRepeatPrevention(true)` excludes the last three familiar cell selections before choosing among the eight cells. Fresh songs do not clear that history. The pitch registers and singing schedule are unchanged.

Gain rises from 350% to 390%, approximately 0.94 dB. A 1000-song check reached 237 PWM units without touching the 240-unit output limiter. Higher tested gains reached the limiter. This is a small increase in signal level; physical loudness still needs listening on the PCB. The board's fixed 100k/1k attenuation network limits how much louder firmware alone can make it. A substantial increase needs a hardware adjustment and listening checks.

The [42-second audition](../../output/birdsong-variety-20261209/ara-motif-session-6087a3370225.mp3) alternates five familiar songs with five fresh melodies. This order illustrates the two styles; the firmware makes a random choice for each song. The CSV beside the recording identifies the compositions and phrase starts. The recording uses the shared synthesis code without loudness normalization and does not simulate the PCB filter or speaker.

```sh
python3 tools/audio/render.py --variety --seed 20261209
```

The 1000-song check selected 498 fresh and 502 existing songs, used all eight familiar cells, and found no repeat within three familiar selections. Phrase completion, pitch, output range and return to silence passed. The existing motif and engine checks passed with address and undefined-behavior sanitizers. The prior `--mixed --seed 20261206` audition retains its exact MP3 hash. Decoding the new MP3 found no full-scale samples. The AVR audio function still has no division helpers. The Uno-compatible build uses 11322 bytes of flash and 934 bytes of static RAM. These checks do not establish physical speaker loudness, distortion or runtime timing.

## Eighty percent current songs, twenty percent fresh melodies, 6 December

Each song now has an independent 20% chance of using a fresh melody. The other 80% keeps the current song generation, including its profile choices, repeated motifs and answering phrases. This is a probability per song, rather than a fixed sequence or a share of playback time. The sketch enables it with `setFreshSongPercent(20)`.

A fresh melody contains six to eight independently shaped notes in one phrase. Its pitches wander through a bounded range, with varied bends, note lengths and breaths. It has no copied cell, second rendition or answering phrase. TrillSong guarantees trills; other fresh melodies have a 65% chance. Gain, register choices and singing schedule are unchanged.

The [44-second audition](../../output/birdsong-mixed-20261206/ara-motif-session-d2d66195ed17.mp3) illustrates eight current-style songs and two fresh melodies. The fresh examples start at approximately 0:10.1 and 0:33.3. The second uses TrillSong to demonstrate trills in a fresh melody. These positions are chosen for the audition. The firmware draws its choice independently for each song. The adjacent CSV labels each song's composition and marks an absent second phrase as `-1`.

```sh
python3 tools/audio/render.py --mixed --seed 20261206
```

Checks on 500 consecutive random songs selected 92 fresh melodies and 408 existing songs. Every fresh melody finished after one phrase; every existing song finished after two. Pitch, output range, silence and restart checks passed, along with the 300 current-motif checks and existing engine regressions. The Uno build uses 11192 bytes of flash and 933 bytes of static RAM. Firmware from commit `6eaa439` was uploaded to Ara on 6 December 2026 through `/dev/cu.usbmodem11201`. avrdude verified all 11192 bytes by flash readback. Physical listening to this upload remains unconfirmed.

## Less regular intervals and more trills, 5 December

The owner liked the motif approach on Ara but found some melodies too cute and missed the trills. The [revised 49-second audition](../../output/birdsong-motifs-20261205-trills/ara-motif-session-bd5feb2d6ca7.mp3) keeps the repeated cells and answering phrases. It replaces the intervals near a musical scale with uneven ratios and small pitch deviations chosen once for each cell note. The revised contours use more returns and skips. The repeat copies those pitches, so the cell remains recognisable.

The answer now shifts the cell's second occurrence by a small amount instead of replacing its intervals with a descent to a long home note. Its final note retains the cell's pitch and trill. Song and Cascade cells now have a 65% trill chance, previously 33%. TrillSong still guarantees a trill. Each trill lasts 86 to 118 control ticks, approximately 0.34 to 0.46 seconds, previously 65 to 89 ticks. The final note gains another 12 ticks in the answer. Bends are slightly deeper. Gain, register choices and singing schedule are unchanged.

The 300-song checks passed with 233 trilled songs and an output peak of 192 out of 244 PWM units. They also check that the answer preserves the phrase's trill choice. The existing engine's regression checks passed. The Uno build uses 10402 bytes of flash and 931 bytes of static RAM. Firmware from commit `323748f` was uploaded to Ara on 5 December 2026 through `/dev/cu.usbmodem1201`. avrdude verified all 10402 bytes by flash readback. Physical listening to this upload remains unconfirmed.

```sh
python3 tools/audio/render.py --motifs --seed 20261205 --output output/birdsong-motifs-20261205-trills
```

## Motif composer, 5 December

The [45-second audition](../../output/birdsong-motifs-20261205/ara-motif-session-8be9496ea871.mp3) tries a different way of composing. Each song builds a cell of two, three or four notes and repeats its pitches, rhythm and trill placement. The repeat changes its final pitch slightly. A second phrase recalls the opening and changes the ending to settle on a home pitch. Five interval ratios around that home pitch replace the existing contour offsets. Smaller note bends leave the intervals easier to hear. The oscillator, trill synthesis, 350% gain and register choices are shared with the existing engine.

TrillSong examples always include a trill in their cell. Song and Cascade cells have a 33% chance. A trill repeats with its cell. This audition uses the same composer for all three profiles, with TrillSong selecting the guaranteed ornament. It does not reproduce Cascade's old descending contour. The new composer replaces the existing held-note choices with a steady, fading final note of approximately 0.25 seconds.

The owner approved this audition, and the sketch now enables the composer through `setMotifComposition(true)`. The firmware was uploaded on 5 December 2026 through `/dev/cu.usbmodem11201`. avrdude verified all 10456 bytes by flash readback. The build uses 931 bytes of static RAM, leaving 1117 bytes. Physical listening to the upload remains unconfirmed. The 9 to 20 minute waits, 50% singing chance and startup song remain unchanged.

The ten examples illustrate the approach rather than its normal profile probabilities. The adjacent CSV records song starts and pitch ranges. Reproduce the audition with:

```sh
python3 tools/audio/render.py --motifs --seed 20261205
```

The preceding command describes the original audition at commit `9638a71`. Current source produces the revised composer above. The saved recordings preserve both auditions.

The renderer checks 300 experimental songs across all three registers for completion, related openings, home endings, pitch range, unclipped output and restart. These checks passed with 174 trilled songs and a peak of 192 out of 244 PWM units. The existing engine's regression checks also passed. Desktop rendering cannot establish how the new composition will sound through Ara's speaker.

## Favour the central register with lower and higher choices, 2 December

The owner wants to keep lower and higher options while favouring the setup used by the 3.5 to 4.8 kHz example in the latest reel. Register choices remain 11, 13 and 15 semitones above the original experiment. Their weights are now 20% lower, 60% central and 20% higher. The central choice is register 13, used by that example. The example's range is not a fixed band: generated contours and gestures can extend above or below it.

The 500-song pitch review measured a mean active melodic target of 3791 Hz. Six of 978 melodic phrases stayed entirely above 4 kHz; approximately 69% of active targets lay between 3.2 and 4.4 kHz. A separate 5000-seed check selected the lower, central and higher registers 1001, 2992 and 1007 times, approximately 20%, 60% and 20%. The regression check requires a mean between 3.5 and 4.0 kHz, at least 60% of active targets between 3.2 and 4.4 kHz and some higher accents above 5 kHz.

Melody generation, base range, timing, trills, held notes, repeats and gain remain unchanged. Firmware from commit `0ac7b56` was uploaded to Ara on 2 December 2026. avrdude verified all 9554 bytes by flash readback. Physical listening to this upload remains unconfirmed. Earlier reels retain their original register weights.

## All registers two semitones lower, 2 December

The owner still found the uploaded revision too high and requested another lower-pitched audition. Register choices are now 11, 13 and 15 semitones above the original experiment, previously 13, 15 and 17. Their probabilities remain 80%, 19% and 1%. This lowers each register by approximately 11% in frequency, including the rare short calls. The melodic base remains 1650 to 1950 unscaled Hz. Lower-register bases now span approximately 3.1 to 3.7 kHz, with contours moving above and below that range.

The 500-song check with seed `20261202` measured a mean active melodic target of 3467 Hz, previously 3891 Hz. Of 978 melodic phrases, two stayed entirely above 4 kHz. Approximately 77% of active targets lay between 2.8 and 4.0 kHz. The current regression limits require a mean between 3.2 and 3.7 kHz, at least 60% of active targets between 2.8 and 4.0 kHz, fewer than 10% entirely high phrases, and some accents above 4.4 kHz. The previous section's checks and recordings describe the earlier audition.

Melody contours, rhythms, preferred contour weights, occasional trills, held notes, repeats, gain and song timing remain unchanged. This revision has not been uploaded to Ara.

The [lower-register reel](../../output/birdsong-session-20261202-lower-registers/ara-melody-session-49d5ac0501fb.mp3) contains ten fresh examples over approximately 52 seconds. Eight use the lower register and two use the middle register. Seven repeat exactly and three have a new second melody. The first example spans approximately 3.5 to 4.8 kHz; the third, at 0:10.1, explores approximately 2.2 to 3.9 kHz. Pitch ranges and phrase details are in the adjacent CSV. The profile order is illustrative, with two seconds between songs. Reproduce it with:

```sh
python3 tools/audio/render.py --session --seed 2026120202 --output output/birdsong-session-20261202-lower-registers
```

## Melodies centred near 3.8 kHz, 2 December

The owner liked the melodic movement in the 3.8 to 5.5 kHz example but wanted fewer phrases staying entirely above 4 kHz. Melodic voices now choose an unscaled base of 1650 to 1950 Hz, previously 1850 to 2499 Hz. At the usual lower register this gives a base of approximately 3.5 to 4.1 kHz. Contours, note sweeps, bends and trills still move around that base; there is no new hard pitch ceiling. Register selection remains 80% lower, 19% middle and 1% highest. The earlier rare short-call profiles retain their existing base range.

A paired check of 500 random songs with seed `20261202` measured 978 melodic phrases. The active-control-update mean fell from 4722 to 3891 Hz. Phrases whose active pitch targets were all above 4 kHz fell from 397 to 11, approximately 41% to 1%. The proportion of active targets between 3.2 and 4.4 kHz rose from approximately 33% to 71%. These measurements describe synthesis targets, rather than speaker recordings or a loudness-weighted pitch estimate. The regression check requires a mean between 3.6 and 4.1 kHz, fewer than 10% entirely high phrases, at least 60% of active targets within 3.2 to 4.4 kHz, and some accents above 5 kHz.

The random draw count is unchanged, so reusing a preview seed retains its profiles, registers, contours, rhythm, held-note choices and repeat choices. Pitch bases are lowered. Waits, singing chance and gain remain unchanged. Firmware from commit `88fb90b` was uploaded to Ara on 2 December 2026. avrdude verified all 9554 bytes by flash readback. Physical listening to this upload remains unconfirmed.

The [lower-centred comparison reel](../../output/birdsong-session-20261202-lower-centres/ara-melody-session-d9dd92881b32.mp3) replays the ten examples from the pitch review below with the revised pitch bases. It has the same 51-second length and example timestamps, so the two reels can be compared directly. The first example now spans approximately 3.2 to 4.9 kHz. The adjacent CSV records all revised pitch target ranges. Reproduce it with:

```sh
python3 tools/audio/render.py --session --seed 20261202 --output output/birdsong-session-20261202-lower-centres
```

## Pitch review reel, 2 December

The [pitch review reel](../../output/birdsong-session-20261202/ara-melody-session-55d543688d0d.mp3) contains ten fresh examples over approximately 51 seconds using the current firmware engine, 350% gain and 80%/19%/1% register weights. The melodic profile order is illustrative, with two seconds between songs. This seed selects six lower-register songs and four middle-register songs, with no highest-register songs. Five examples repeat exactly and five introduce a new second melody. The firmware settings have not changed.

| Example | Start | Register | Active pitch target range |
| --- | --- | --- | --- |
| 1 | 0:00.0 | Middle | 3814 to 5496 Hz |
| 2 | 0:05.1 | Lower | 4198 to 5139 Hz |
| 3 | 0:09.7 | Lower | 4263 to 5535 Hz |
| 4 | 0:14.7 | Lower | 3797 to 5096 Hz |
| 5 | 0:20.2 | Lower | 4348 to 5480 Hz |
| 6 | 0:25.9 | Lower | 3577 to 5823 Hz |
| 7 | 0:31.3 | Middle | 3788 to 6383 Hz |
| 8 | 0:36.3 | Lower | 4073 to 5957 Hz |
| 9 | 0:41.2 | Middle | 3967 to 6877 Hz |
| 10 | 0:46.8 | Middle | 4751 to 6777 Hz |

These are synthesis pitch targets over both phrases, not frequencies measured from the physical speaker. The adjacent CSV also records the second phrase's start, motif and held-note details. Reproduce the reel with:

```sh
python3 tools/audio/render.py --session --seed 20261202 --output output/birdsong-session-20261202
```

## Fewer high-register songs, 1 December

The register weights are now 80% lower, 19% middle and 1% highest, previously 60%, 38% and 2%. Register pitches themselves are unchanged. Lower-register songs still contain pitch sweeps and can reach higher frequencies within a melody. Favourite contour weights, occasional trills, held notes, gain and the 60/40 melody split remain unchanged.

## Random waits of 9 to 20 minutes, 1 December

Ara now draws a fresh wait uniformly between 9 and 20 minutes before each attempt to sing. Each attempt still has a 50% chance of singing, so the average gap between songs is 29 minutes. Skipped attempts can make the gap longer than 20 minutes. She still sings once on startup.

Firmware from commit `6c20126` was uploaded to Ara on 1 December 2026. avrdude verified all 9540 bytes by flash readback. Physical listening to this upload remains unconfirmed.

## Occasional trills, 28 November

Each newly generated melodic phrase now has a 33% chance of allowing trills. This applies to Song, TrillSong and Cascade, including their endings. Previously, every melodic phrase planned two trill positions and could add a trilled ending. When allowed, trills keep their existing sound and placement rules. A held note can replace a planned trill, so the audible frequency can be slightly lower than 33%.

An exact repeat preserves the first phrase's trill choice. A new second melody draws its own choice. The earlier rare Lively call remains unchanged. Waits, singing chance, register weights, favourite contours, held notes and the 60/40 melody split remain unchanged.

Across 5000 initial phrases per melodic profile, 1662 Song, 1671 TrillSong and 1675 Cascade phrases contained audible trills, approximately one third each. Firmware from commit `f9360d1` was uploaded to Ara on 28 November 2026. avrdude verified all 9542 bytes by flash readback. Physical listening to this upload remains unconfirmed.

## Lower register reduced to 60%, 27 November

The register probabilities are now 60% lower, 38% middle and 2% highest. Preferred contour weights, held-note adjustments and the 60% exact repeat versus 40% new second melody remain unchanged. Firmware from commit `aedc8c3` was uploaded to Ara on 27 November 2026. avrdude verified all 9510 bytes by flash readback. Physical listening to this upload remains unconfirmed. The third reel below preserves the preceding 75% lower-register audition.

The [fourth reel](../../output/birdsong-session-20261127-reel4/ara-melody-session-a8394568cc39.mp3) contains ten fresh examples over approximately 59 seconds at the new register weights. This seed gives seven lower-register and three middle-register songs, with five exact repeats and five new second melodies. The third and fifth examples start with preferred contours 38 and 27 in the lower register; the last starts with preferred contour 44 in the middle register. Held notes occur around 0:05.8, 0:18.2, 0:35.8 and 0:52.1. The adjacent CSV records pitch ranges and phrase details. Reproduce it with:

```sh
python3 tools/audio/render.py --session --seed 2026112704 --output output/birdsong-session-20261127-reel4
```

## Favour lower songs and steadier held notes, 27 November

The owner preferred examples three and ten in the second reel. Both use the Song voice in register 13, the lower register. Their active pitch targets span 2818 to 4990 Hz and 3015 to 5524 Hz respectively. Example three repeats contour 44. Example ten uses contour 38 followed by contour 27. These are generated gliding melodies, so each has a range of frequencies rather than one fixed note.

The lower, middle and highest register probabilities are now 75%, 23% and 2%. Random voice selection gives Song 65%, TrillSong 25%, Cascade 7% and earlier calls 3% combined. Within Song, contours 44, 38 and 27 each receive eight times the weight of another contour. Recent contours are excluded before drawing, including for a new second melody. Rhythm and individual gestures still vary; the preferred recordings are not replayed verbatim.

Held notes now last 88 to 120 control ticks, approximately 0.34 to 0.47 seconds. They take their pitch from the previous note's endpoint, or the next note's starting pitch for an opening hold. Drift is reduced from up to 45 to 6 unscaled Hz, and curvature from up to 25 to 3 Hz. The control-update check allows at most 30 Hz of departure from that anchor after register scaling. Trill modulation remains suppressed during held notes. This is a listening revision, not a claim that the resulting phrases fit a musical scale.

The 9 to 25 minute waits, 50% singing chance, 60% exact repeat versus 40% new second melody, startup song and 350% gain remain unchanged. This revision has not been uploaded to Ara.

The [third reel](../../output/birdsong-session-20261127-reel3/ara-melody-session-b50c10a82ea5.mp3) demonstrates ten examples over approximately 57 seconds. The opening uses preferred contour 38; the fifth example's second phrase also uses contour 38. Held notes can be heard around 0:05.8, 0:26.5 and 0:37.9. All ten examples use the lower register in this seed, with six exact repeats and four new second melodies. The profile order remains illustrative. The adjacent CSV includes active pitch target ranges and repeat details. Its held duration column totals held time across both phrases, rather than measuring one uninterrupted note. Reproduce it with:

```sh
python3 tools/audio/render.py --session --seed 2026112703 --output output/birdsong-session-20261127-reel3
```

## Shorter waits, fewer high songs and melody repeats, 27 November

Ara now draws a fresh wait uniformly between 9 and 25 minutes before each attempt to sing, keeping the 50% chance of singing. The average gap between songs is 34 minutes. Skipped attempts can make the gap longer than 25 minutes. She still sings once on startup.

The register weights are now 44% lower, 54% middle and 2% highest. The highest register was previously a 10% choice. Gain remains 350%.

Each song has a 60% chance of repeating its first melody exactly, including note order, pitch, rhythm, trills, ending and held notes. The other 40% generates a fresh second melody in the same voice and register, avoiding the last three contours. Every song still contains two phrases. The earlier answering-phrase transformations have been removed. A held note in a repeated melody now occurs in both phrases; a new second melody chooses its own held-note gesture.

The [new demo reel](../../output/birdsong-session-20261127/ara-melody-session-ef25b4205a5c.mp3) contains ten examples over approximately 58 seconds, with two seconds between songs. Five repeat exactly and five play a new second melody. The first three examples repeat; the fourth, starting around 0:18.4, introduces a new second melody around 0:21.9. This seed contains only lower and middle registers. The small sample does not measure the 60% repeat probability or 2% highest-register probability. The adjacent `melody-session.csv` records repeat choices and second-phrase start times. Reproduce it with:

```sh
python3 tools/audio/render.py --session --seed 20261127 --output output/birdsong-session-20261127
```

The [second reel](../../output/birdsong-session-20261127-reel2/ara-melody-session-c607294ce083.mp3) contains ten fresh examples over approximately 57 seconds. Six repeat exactly and four play a new second melody. The opening example changes melody around 0:02.8; the next example starts around 0:06.8 and repeats around 0:09.2. This seed also contains only lower and middle registers. Reproduce it with:

```sh
python3 tools/audio/render.py --session --seed 2026112702 --output output/birdsong-session-20261127-reel2
```

This revision has not been uploaded to Ara. Earlier recordings below retain their original settings.

## Random waits of 9 to 30 minutes, 26 November

Ara now draws a fresh wait uniformly between 9 and 30 minutes before each attempt to sing. Each attempt has a 50% chance of starting a song. After every attempt, including a skipped one, she draws another wait. She still sings once on startup.

The average wait between attempts is 19.5 minutes. With the 50% singing chance, the average gap between songs is 39 minutes. Skipped attempts can make the gap longer than 30 minutes.

Firmware from commit `590f51b` was uploaded to Ara on 26 November 2026. avrdude verified all 10162 bytes by flash readback. Physical listening to this upload remains unconfirmed.

## Random waits of 9 to 60 minutes, 25 November

Ara now draws a fresh wait uniformly between 9 and 60 minutes before each attempt to sing. Each attempt has a 50% chance of starting a song. After every attempt, including a skipped one, she draws another wait. She still sings once on startup.

The average wait between attempts is 34.5 minutes. With the 50% singing chance, the average gap between songs is 69 minutes. Skipped attempts can make the gap longer than 60 minutes.

Firmware from commit `db4b82d` was uploaded to Ara on 25 November 2026. avrdude verified all 10162 bytes by flash readback. Physical listening to this upload remains unconfirmed.

## Random waits of 9 to 120 minutes, 25 November

Ara now draws a fresh wait uniformly between 9 and 120 minutes before each attempt to sing. Each attempt still has a 50% chance of starting a song. After every attempt, including a skipped one, she draws another wait. She still sings once on startup.

The average wait between attempts is 64.5 minutes. With the 50% singing chance, the average gap between songs is 129 minutes, or two hours and nine minutes. Skipped attempts can make the gap longer than 120 minutes.

Firmware from commit `e6f30b7` was uploaded to Ara on 25 November 2026. avrdude verified all 10162 bytes by flash readback. Physical listening to this upload remains unconfirmed.

## A chance to sing every 18 minutes, 25 November

Ara now makes one attempt every 18 minutes, with a 50% chance of singing at each attempt. If she skips one, she waits another 18 minutes before trying again. This gives an average of one song every 36 minutes, with longer gaps possible. She still sings once on startup.

Firmware from commit `8e0969d` was uploaded to Ara on 25 November 2026. avrdude verified all 10128 bytes by flash readback. Physical listening to this upload remains unconfirmed.

## Less frequent singing, 24 November

Ara now waits 340 to 740 seconds between attempts to sing, twice the previous 170 to 370 seconds. Each attempt still has a 50% chance of starting a song. This gives an average of one song every 18 minutes, previously nine minutes. The minimum interval is five minutes and 40 seconds; skipped attempts can produce much longer gaps. She still sings once on startup. Song generation and volume remain unchanged.

Firmware from commit `8b95b54` was uploaded to Ara on 24 November 2026. avrdude verified all 10162 bytes by flash readback. Physical listening to this upload remains unconfirmed.

## Shorter held notes and held openings, 24 November

Held notes now last 112 to 168 control ticks, approximately 0.44 to 0.66 seconds. This is a modest reduction from the previous 0.5 to 0.75 seconds. The chance of selecting a held note remains 30% for Song and TrillSong. One third of those selected songs begin with it. The rest place it later in the first phrase or in the answer. Each selected song still has exactly one held gesture.

The [fifth reel](../../output/birdsong-session-20261124-reel5/ara-melody-session-7dcc0e805ac6.mp3) contains ten examples over approximately 53 seconds. The last melody, around 0:49, opens with a held note of approximately 0.56 seconds. Other held notes occur around 0:05.8, 0:34.3 and 0:39. The seed was selected to include an opening example and later held gestures; this showcase does not measure their normal frequency. Gain, register choices, cadence and maximum of two renditions remain unchanged. Reproduce it with:

```sh
python3 tools/audio/render.py --session --seed 2026112406 --output output/birdsong-session-20261124-reel5
```

Firmware from commit `3ded42e` was uploaded to Ara on 24 November 2026. avrdude verified all 10162 bytes by flash readback. Physical listening to this upload remains unconfirmed.

## Occasional held notes, 24 November

The first held-note revision gave Song and TrillSong a 30% chance of including one held note, lasting 0.5 to 0.75 seconds. The latest revision shortens that range and deliberately includes opening gestures, as described above. Slight pitch drift and curvature, a softer level and longer attack and release remain. Trill pulses are suppressed for the held gesture. The remaining phrasing, 350% gain, register weights and two-rendition maximum are unchanged.

The [fourth demo reel](../../output/birdsong-session-20261124-reel4/ara-melody-session-e6083c057ce4.mp3) contains ten examples over approximately 55 seconds. Held notes begin around 0:08.9 and 0:24.1 and last approximately 0.74 and 0.61 seconds. The adjacent `melody-session.csv` records their exact locations and durations as well as song details. The demo uses the same illustrative profile order as the previous reels and a new seed:

```sh
python3 tools/audio/render.py --session --seed 2026112404 --output output/birdsong-session-20261124-reel4
```

This revision has not been uploaded to Ara.

## Looser cadence, 24 November

The owner identified a recurring short-short-long cadence in otherwise successful melodies. This revision removes the four fixed rhythm templates, fixed midpoint breath, predictable trill positions and matching opening/closing durations. Songs contain six to eight syllables, organised into irregular groups. Their gestures range from brief chirps to longer whistles and trills. Group boundaries have longer breaths; the answering phrase chooses its own syllable durations and breath positions rather than applying one tempo change to the whole rhythm.

Trills can open, interrupt or close a phrase. Endings can be brief, fading, trilled or left as the generated gesture. The answering phrase has a separate ending choice. Brief endings retain a short release ramp, so they do not simply switch the waveform off. The existing melody contours, trills, 350% gain, 40%/50%/10% register choices and maximum of two renditions remain.

The [third demo reel](../../output/birdsong-session-20261124-reel3/ara-melody-session-edab85a26172.mp3) showcases ten melody and trill examples over approximately 53 seconds. It is a melody demonstration, with a chosen profile order and generated note details, rather than a comparison of pitches. It uses seed `2026112403`, with two seconds between songs. The adjacent `melody-session.csv` records starts, durations, profiles and registers. Reproduce it with:

```sh
python3 tools/audio/render.py --session --seed 2026112403 --output output/birdsong-session-20261124-reel3
```

This revision has not been uploaded. Listening determines whether the cadence now feels less predictable.

## Melody-focused revision, 24 November

Gain is now 350%. No motif can play more than twice in one song. The register choices remain unchanged at 40% lower, 50% middle and 10% highest.

Random selection gives Song 45%, TrillSong 45%, Cascade 7%, and the earlier short-call profiles 3% combined. Repeat prevention tracks tunes rather than voice categories, allowing different melodic songs to follow each other. Twelve base contours can each play forward, backward, inverted, or backward and inverted, providing 48 melodic contour variations. The last three selected contours are avoided. Songs also vary rhythm, note shapes, trill placement and breaths. The second rendition can change its phrase order, tempo and pitch slightly; the latest revision above also changes its syllable-by-syllable rhythm. The earlier call profiles remain occasional choices; melody and trill songs now use six to eight syllables per rendition.

The [one-minute melody demo](../../output/birdsong-session-20261124/ara-melody-session-7b0cefecc223.mp3) showcases ten examples generated by the current engine at 350% gain, using the agreed register choices. The profile order was chosen to illustrate different melodies and trills, rather than to measure random selection probabilities. Register choices and all note details are generated from seed `20261124`. The normal waits between songs are shortened to two seconds. No pitch comparison, normalization, reverb or speaker simulation is applied.

| Start | Example |
| --- | --- |
| 0:00 | Melody |
| 0:06 | Melody and trills |
| 0:12.4 | Melody |
| 0:17.5 | Longer trill phrases |
| 0:24.6 | Melody |
| 0:30.3 | Cascade |
| 0:35.4 | Melody and trills |
| 0:41.8 | Melody |
| 0:47.9 | Melody and trills |
| 0:54.6 | Closing melody |

`output/birdsong-session-20261124/melody-session.csv` records the exact starts, durations, profiles, contour IDs, registers and maximum rendition count. To reproduce the demo:

```sh
python3 tools/audio/render.py --session
```

A [second reel](../../output/birdsong-session-20261124-reel2/ara-melody-session-0fa4c8d150ce.mp3) contains ten fresh examples over approximately 57 seconds. It uses the same gain, register weights, two-rendition limit and profile order, with seed `2026112402`. Its individual song details are in the adjacent `melody-session.csv`. Reproduce it with:

```sh
python3 tools/audio/render.py --session --seed 2026112402 --output output/birdsong-session-20261124-reel2
```

This revision is prepared for listening review and has not been uploaded to Ara.

## Less repetition, 23 November

This revision made the highest register a 10% choice, with 40% lower and 50% middle. It used 400% gain; the current gain is 350%.

The owner reported hearing the same two songs frequently. The earliest song profiles reused one eight-syllable pitch contour, fixed trill positions and three renditions. The 23 November revision introduced six contours, four rhythm patterns, variable phrase lengths, trill positions, sweep directions, note lengths and breaths. It allowed two or three renditions. The current revision above expands the contours and caps every song at two renditions.

That revision avoided consecutive voice categories. The current version instead avoids the last three tune contours, so melodic voices can follow each other without forcing an unrelated short call between them. Startup mixes sixteen analogue readings with their timing instead of seeding from one reading. This reduces reliance on a single input value; it does not guarantee different startup sequences.

The earlier audio samples below capture preceding versions. Rendering the current code produces the new phrasing.

## Songs and trills, 23 November

The first 400% song revision added three profiles built from an opening chirp, a motif, an answering phrase and trills. The recordings in this section use eight syllables and three renditions. The current generator varies that structure as described above. A song keeps one voice and one register throughout.

The [33-second comparison](../../output/birdsong-songs/ara-song-comparison-1aac9e961ad2.mp3) plays a preceding voice followed by the new profiles. All four use 400% gain, the same seed and a fixed register of eleven semitones above the original experiment:

| Start | Voice | Phrasing |
| --- | --- | --- |
| 0:00 | [Previous whistle](../../output/birdsong-songs/00-previous-whistle-cb566b9a9bd7.mp3) | A reference for the preceding Soft voice |
| 0:04.5 | [Motif song](../../output/birdsong-songs/01-motif-song-98523380e25e.mp3) | Opening chirps, repeated phrases and two trills per rendition |
| 0:14 | [Trill song](../../output/birdsong-songs/02-trill-song-327def474e36.mp3) | Four longer trills per rendition, with short answering chirps |
| 0:23.5 | [Cascade song](../../output/birdsong-songs/03-cascade-song-c67349b0aa51.mp3) | Descending chirps separated by trills and short breaths |

The rendered new songs last approximately 6.3, 8.0 and 5.2 seconds respectively. Song trills pulse almost to silence at 18 to 28 pulses per second, alongside pitch modulation. These profiles use a single sine oscillator, without the secondary tone or noisy onset of the earlier timbre experiments. The goal is a more recognisable song; naturalness still needs listening through Ara's speaker.

The first song selection pool favoured longer songs but still assigned 25% to earlier calls. The current selection is 90% melody/trill songs, 7% cascades and 3% earlier calls, as described above. Attempt intervals and the chance of remaining silent are unchanged.

The [random-song preview](../../output/birdsong-songs/04-random-song-mix-4ead8b466b3f.mp3) demonstrates the actual weighted selection and variable register, with the long pauses shortened. Its songs begin at 0:00, 0:13 and 0:26.

To reproduce these recordings:

```sh
python3 tools/audio/render.py --songs
```

These previews use seed `20261123`. Their PCM output maps the almost-nine-bit PWM range into 16-bit audio, so samples above 127 do not wrap. The comparison preserves the full first song in each section. No loudness normalization or reverb is applied. Earlier previews below retain their original settings.

## Listen

### Higher register samples, 23 November

The owner reported that the longer songs still sometimes sounded like a human whistle and requested higher-register samples. These recordings keep the song profiles, random seed, phrasing and 400% gain fixed. The first uses the top of the preceding firmware's range; the others raise it by another two, four and six semitones. The recordings were auditions and did not change the Arduino.

The [38-second comparison](../../output/birdsong-registers/ara-higher-register-comparison-1a4b429c15e7.mp3) repeats the same TrillSong at each pitch:

| Start | Register | Peak pitch across all three sample songs |
| --- | --- | --- |
| 0:00 | Previous upper register, +11 above the original experiment | 4718 Hz |
| 0:09.5 | [Two semitones higher](../../output/birdsong-registers/01-higher-plus13-258fffb48861.mp3) | 5295 Hz |
| 0:19 | [Four semitones higher](../../output/birdsong-registers/02-higher-plus15-525dd595ca4d.mp3) | 5943 Hz |
| 0:28.5 | [Six semitones higher](../../output/birdsong-registers/03-higher-plus17-536e5a100077.mp3) | 6672 Hz |

Each linked full sample contains Song at 0:00, TrillSong at 0:11 and Cascade at 0:22. They use seed `20261123`, with fixed pitch multipliers of 1.888, 2.119, 2.378 and 2.670. No sample reaches the engine's 7000 Hz pitch ceiling. The renderer rejects previews that hit that ceiling, to prevent flattened pitch contours from obscuring the comparison. Measurements are recorded in `output/birdsong-registers/register-peaks.csv`. A waveform cycle-count check also confirmed increasing pitches in the generated audio.

These previews use the constructor's fixed pitch multiplier. The owner subsequently requested all three higher registers as defaults, biased toward the upper choices. The configuration below implements that request. No speaker or enclosure response is simulated in the recordings.

To reproduce the samples:

```sh
python3 tools/audio/render.py --registers
```

The [comparison recording](../../output/birdsong/ara-voice-comparison.mp3) plays these approaches in order. Each section contains three bouts, with the long waits between songs shortened for auditioning.

| Start | Voice | Change |
| --- | --- | --- |
| 0:00 | [Current reference](../../output/birdsong/00-current-reference.mp3) | Existing sketch through a desktop oscillator adapter |
| 0:26.5 | [Soft whistles](../../output/birdsong/01-soft-whistles.mp3) | Longer whistles, slower volume contours and curved pitch sweeps |
| 0:53 | [Garden calls](../../output/birdsong/02-garden-calls.mp3) | Shorter syllables and a five-call motif |
| 1:19.5 | [Lively trills](../../output/birdsong/03-lively-trills.mp3) | Garden calls with pitch and volume flutter in selected syllables |

All new voices generate a motif, repeat it with a small pitch offset, then stop. They use frequencies measured in hertz rather than notes chosen from scales. Pitch and volume change throughout each syllable. The original profiles use a sine wave. The new variations below also try a second tone and a noisy onset. No profile uses recordings or added background audio.

The new voices now sing approximately eleven semitones higher than the first experiment, three semitones above the previous revision. Their pitch contours are multiplied by 1.888, with timing and volume preserved. The [register comparison](../../output/birdsong/soft-register-comparison.mp3) plays the original soft voice first, then the higher version at 0:26.5. Both use the same seed and phrases. The [original register](../../output/birdsong/04-soft-original-register.mp3) is also available separately. Passing `1000` as the second `BirdVoice` constructor argument selects that original register.

The [earlier short pitch comparison](../../output/birdsong/ara-register-steps-original-five-eight-5a592528fa73.mp3) plays the same phrase in its original register at 0:00, five semitones higher at 0:05, and eight semitones higher at 0:10. The [eight-semitone soft voice with a distinct filename](../../output/birdsong/ara-soft-plus-eight-semitones-b014f8cdde3f.mp3) remains available. A stale player cache is a possible explanation for hearing the same pitch, but has not been confirmed.

Run `python3 tools/audio/compare_registers.py` to recreate these files from the three saved Git revisions. This requires Git and ffmpeg. The script checks pitch ratios by counting waveform cycles with a threshold that excludes low-level encoding noise. The measured ratios are 1.3352 and 1.5862 relative to the original. It records results in `output/birdsong/register-verification.json` and gives each published audio file a filename containing its content hash.

After rendering the current voice, run `python3 tools/audio/compare_registers.py --current` for the [eight-versus-eleven comparison](../../output/birdsong/ara-register-steps-eight-eleven-a0ee560fcd89.mp3). The previous register plays at 0:00 and the new register at 0:05. The [new soft voice](../../output/birdsong/ara-soft-plus-eleven-semitones-0c4e28d480c3.mp3), [garden calls](../../output/birdsong/ara-garden-plus-eleven-semitones-84c231880d9a.mp3) and [lively trills](../../output/birdsong/ara-lively-plus-eleven-semitones-d11c2885fdfb.mp3) have distinct filenames. The measured pitch ratio is 1.8858 relative to the original, approximately 19% higher than the eight-semitone version.

## Register settings

The firmware chooses one of three registers per song. These constants near the top of `ara_birdsong.ino` set the offsets above the original experiment and their relative weights:

```cpp
constexpr uint8_t LOWER_REGISTER_SEMITONES = 11;
constexpr uint8_t MIDDLE_REGISTER_SEMITONES = 13;
constexpr uint8_t UPPER_REGISTER_SEMITONES = 15;
constexpr uint8_t LOWER_REGISTER_WEIGHT = 20;
constexpr uint8_t MIDDLE_REGISTER_WEIGHT = 60;
constexpr uint8_t UPPER_REGISTER_WEIGHT = 20;
```

These are now eleven, thirteen and fifteen semitones above the original experiment, two semitones below the preceding weighted register choices. Their probabilities are now 20%, 60% and 20% respectively. Ara keeps the chosen register through the whole song and every repeat. `setRegisterChoices()` accepts the three registers and their relative weights; all-zero weights fall back to equal probabilities. The supported pitch table now covers 0 through 17 semitones. Out-of-range register values clamp to 17. The older `setRegisterRange()` method remains available for an equally weighted inclusive range.

Random motifs can exceed the pitch targets in the fixed auditions. The engine retains its 7000 Hz frequency limit; in the latest 200-song check it limited 831 of 191459 active control updates, approximately 0.4%. Those parts of the pitch contour flatten at the limit. This is not a claim of unlimited pitch headroom.

The firmware chooses a voice at random using the song weighting above. It retains Soft, Garden, Lively, Chirps, Liquid and Textured alongside Song, TrillSong and Cascade. The voice remains fixed through the song and its repeats. Consecutive songs can choose the same voice. To audition a fixed voice, replace the two `voice.triggerRandom()` calls with a call such as `voice.trigger(ara::BirdVoice::TrillSong)`.

`OUTPUT_GAIN_PERCENT` sets the firmware volume. It is now 390, applied before the output limit. The earlier 200% limit was imposed by the experiment's 8-bit sample return type, not by the full Uno PWM output range. The voice now returns a 16-bit sample and accepts gain settings up to 500. Output remains limited to -240 through +240, within Mozzi's default Uno range of -244 through +243. Peaks reaching that limit are clipped, so gain above that point can add distortion. Firmware assertions require the default PWM bias and carrier rate. The early desktop previews retain their historical gain settings; the 9 December audition uses 390%.

[Mozzi's AVR documentation](https://sensorium.github.io/Mozzi/doc/html/hardware_avr.html) describes the almost-nine-bit output range. The bundled library confirms the 244 bias and direct addition of the sample to the PWM compare register. This provides additional digital headroom; physical loudness and distortion still require a listening test. The earlier recommendation that an amplifier was the only remaining option was premature.

`NOISY_ONSETS` is currently `false` in the firmware. The owner reported crackling only during songs after increasing the volume. This setting disables the experimental noise at the start of Textured syllables while preserving its second tone. Earlier audition recordings retain their original noise setting.

Disabling those onsets did not fully remove the crackle. Inspection of the AVR assembly then found signed 32-bit and 16-bit division helpers in the function that generates every audio sample. The sample function now uses explicit magnitude shifts and a precomputed gain multiplier. Its AVR assembly no longer calls division helpers. The owner confirmed that the crackle disappeared after uploading that change at 150% gain.

## Sound shape variations

The [20-second comparison](../../output/birdsong-shapes/ara-shape-comparison-d24496268783.mp3) contains these voices at the same fixed eleven-semitone register, in order:

| Start | Voice | Change |
| --- | --- | --- |
| 0:00 | [Whistle reference](../../output/birdsong-shapes/00-whistle-reference-0c4e28d480c3.mp3) | The preceding soft voice, unchanged |
| 0:05 | [Short chirps](../../output/birdsong-shapes/01-short-chirps-26b5459b54b4.mp3) | 55 to 109 ms calls, an early pitch peak, a falling tail and a decaying volume |
| 0:10 | [Liquid calls](../../output/birdsong-shapes/02-liquid-calls-0d4ece475f2f.mp3) | 94 to 184 ms calls with rapid pitch and volume movement and a quiet second tone |
| 0:15 | [Textured chirps](../../output/birdsong-shapes/03-textured-chirps-4f420806be12.mp3) | The same longer chirp shapes, a second tone and a brief noisy onset |

All four use the same random seed and output scale. The three alternatives use a different sequence of random choices from the reference. The Liquid and Textured profiles share their underlying syllable durations and pitch targets. The second tone runs at three quarters of the main tone's frequency. The noise lasts only at the start of a Textured syllable. These are synthesis experiments; listening determines whether they sound more birdlike.

The separate [variable-register demonstration](../../output/birdsong-shapes/04-variable-register-6fe700dda77c.mp3) uses Short chirps. Its three bouts start at 0:00, 0:08 and 0:16, choosing registers of 8, 11 and 9 semitones respectively.

To reproduce these previews with distinct playback filenames:

```sh
python3 tools/audio/render.py --variations --output output/birdsong-shapes
```

## Reproduce the previews

From the repository root, run:

```sh
python3 tools/audio/render.py
```

The renderer needs Python 3 and a C++ compiler. It also creates MP3 files and the combined comparison when `ffmpeg` is installed. Generated WAV files are ignored by Git. The new voices use seed `20261122`, so the previews are reproducible.

`BirdVoice.h` supplies the synthesis code for both the firmware and the renderer. It uses integer arithmetic, a flash-resident sine table and a fixed array of syllables. Audio runs at 16384 Hz. Control runs at 256 Hz, with pitch and volume ramps between control updates.

The reference executes the existing sketch with desktop replacements for the Arduino clock, random generator and Mozzi oscillator. Its random sequence differs from an Uno's. It represents the existing synthesis method, rather than a recording of a particular physical Ara.

The MP3 files use the same output scale, without loudness normalization, reverb or compression effects. They are resampled to 44100 Hz for encoding. They do not reproduce the PWM output circuit, speaker or enclosure. The physical result still needs a listening test.

## Validation

The last recorded Uno upload uses the 80/20 composition mix from commit `6eaa439`, with 11192 bytes of flash and 933 bytes of static RAM, the bundled Mozzi 2.0.2 and Arduino AVR core 1.8.6. It was uploaded on 6 December 2026 and all 11192 bytes were verified by flash readback. Physical listening to this upload remains unconfirmed. Sustained runtime timing remains unmeasured. The composition checks are recorded in the 5 and 6 December sections above. The existing engine remains available for comparison and passes the regression checks below. Earlier verified uploads are recorded in the dated sections above.

The desktop renderer runs with address and undefined-behavior sanitizers. It checks output range, phrase completion, return to silence and restart across 100 seeds for all nine voices, with both fixed and variable registers. These 1800 phrases exercise every register in the default range and check that the register remains fixed during each song. Older calls must finish within six seconds; the longer songs must finish within twelve seconds. The oscillator is limited to 7000 Hz, below the 8192 Hz Nyquist limit. These checks do not assess how natural the birdsong sounds.

The current sequence of 200 random songs at 350% gain produced 178 melody/trill songs and six short calls, and exercised 47 melodic contour variations. Fifty-one first phrases contained a held note, with 15 opening on it. Held notes are checked against the chosen repeat or new melody behavior, including both occurrences in an exact repeat. Voice and register must remain fixed through both phrases. New contours must avoid the last three; songs must finish and return to silence. The measured output peak was 213 against a bias of 244. The 7000 Hz limit was reached on 72 of 165205 active control updates.

A separate check of 5000 initial song choices selected registers 11, 13 and 15 respectively 1001, 2992 and 1007 times, approximately 20%, 60% and 20%. The same 5000 seeds selected Song in 3213 random voice choices; 1690 initial Song contours were one of the three preferred contours. This is approximately 34%, compared with 6.25% for three of 48 equally weighted contours. Across 5000 song choices, 3020 selected exact repeats, approximately 60%. An additional 1800 melody-pair comparisons check that repeats preserve pitch, level, rhythm and held gestures at every control update, while new second melodies differ. Both phrases must finish within the existing duration limit. Further comparisons at gains of 500 and 65535 check that excessive requests clamp without wrapping.

A one-off comparison against the preceding engine checked 589824 samples across all six voices at each of 100%, 125%, 150%, 175% and 200% gain. Every sample matched. Other percentage settings use a rounded fixed-point multiplier and can differ slightly. `tools/audio/check_avr_audio.py --compiler /path/to/avr-g++` compiles a sample wrapper for ATmega328P and rejects division helper calls in its assembly. This guards against the expensive arithmetic returning; it does not measure actual buffer underruns.

To build with Arduino CLI:

```sh
arduino-cli compile --fqbn arduino:avr:uno --libraries sketches/libraries sketches/ara_birdsong
```
