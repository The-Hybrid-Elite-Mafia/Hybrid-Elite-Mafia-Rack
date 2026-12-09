# HEM Plugin Inventory - function tags for duplicate detection

Total plugins indexed: **131**  
Distinct function tags: **53**

Every `/hem-scout` run reads this file first and refuses to show any
shortlist item whose target function is already covered by a plugin below.

## `ANALYZER_METER`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **Detective** | 5 | THE DETECTIVE — names the song's key, two alternatives and its tuning (see Streets.hpp). Every 8192 samples the spectrum (55 Hz .. 2 kHz) is |
| **LiveWire** | 7 | LIVE WIRE — signal generator (see Streets.hpp). ON fades the input out and the signal in (and back). PINK is white noise through Paul Kellet |
| **LoudnessMeter** | 2 | HEM THE ACCOUNTANT (see Tools.hpp): BS.1770 / EBU R128 loudness, loudness range, true peak, correlation. The audio passes through untouched. |
| **MonitorSphere** | 5 | 42 MONITORSPHERE — hear how a mix will translate, on headphones or one pair of monitors. MODE: BYPASS, NEARFIELD (small studio monitors), CL |
| **Snitch** | 1 | THE SNITCH — tuner (see Streets.hpp). The pitch comes from a YIN detector. MODE says which notes count (a preset of the twelve, or MY NOTES: |
| **Stakeout** | 13 | STAKEOUT — analyzer: frequency bands, stereo position, meters (see Analyzer.hpp). The sound passes untouched. Every 4096 samples a 16384-poi |
| **Witness** | 3 | THE WITNESS — VU meters with clip lights (see Streets.hpp). The sound passes untouched. The needle follows the rectified average (a VU's 300 |

## `CHANNEL_STRIP`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **Chairman** | 18 | THE CHAIRMAN — British-console channel: preamp, three-band EQ with a low cut, analog noise (see ToneShop.hpp). In order: INPUT and PHASE, th |
| **ChannelMatrix** | 80 | 29 CHANNELMATRIX — a modular channel strip whose modules can be put in any order: PRE        saturation (ODD / EVEN / DENSE / EXTREME), HP a |
| **ConsoleCore** | 46 | 28 CONSOLECORE — a large-format console channel: INPUT (line and mic gain, analog THD, -20 dB pad, polarity, 18 dB/oct HP and 12 dB/oct LP,  |
| **EmberStrip** | 18 | 31 EMBERSTRIP — a warm tube channel: INPUT (polarity, HP OFF / 60 / 110 Hz, SENSITIVITY into the tube, DRIVE), TONE (switchable bass shelf,  |
| **InsideMan** | 16 | INSIDE MAN — channel strip: gate / expander, compressor, four-band EQ, rotate, clip guard (see ToneShop.hpp). Signal: PHASE, then the EQ and |
| **LeadSuite** | 6 | 11 LEADSUITE — a whole vocal chain on six faders: BASS, TREBLE, COMPRESS, REVERB, DELAY, PITCH (doubler). Each fader -10 .. +10 with three f |
| **Strapped** | 6 | STRAPPED — guitar mix desk: mode voicing, re-amp, six coloured faders (see Hideout.hpp). Order: SENSITIVITY, the MODE's voicing EQ, RE-AMP ( |
| **VoxKit** | 17 | MOUTHPIECE, SLINGER and STREET TEAM — the voice and guitar dynamics and the channel (see Hideout.hpp). |

## `COMP_BUS_MASTER`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **MixBond** | 15 | 32 MIXBOND — stereo mix-bus glue: a linked VCA compressor with stepped ATTACK (0.1 .. 30 ms), RELEASE (0.1 .. 1.2 s or AUTO, which lengthens |
| **TheDon** | 7 | THE DON — old-school broadcast bus compressor, feedback detector (see Arsenal.hpp). |

## `COMP_FET`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **Hitman** | 23 | HEM HITMAN — dual FET peak compressor (see Hitman.hpp). |
| **QuickDraw** | 12 | QUICK DRAW — the fast transistor (FET) limiting amplifier (see Arsenal.hpp). INPUT drives the signal into the FET stage (more input = more l |
| **StrikeClamp** | 14 | 20 STRIKECLAMP — fast character compression (FET style): INPUT drives the signal into a fixed threshold, ATTACK 1..7 and RELEASE 1..7 where  |

## `COMP_MULTIBAND`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **BandCouncil** | 14 | 22 BANDCOUNCIL — six-band dynamics: four bands split by LOW / MID / HIGH crossovers (2..5), plus two floating bands (FREE 1, FREE 6) placed  |
| **MoreDynamics** | 13 | Wave 7 dynamics: VCA COMP, PUNCH COMP, FOCUS BUS, DIODE BUS, GATE, MULTIBAND (see MoreDynamics.hpp). |
| **Territory** | 13 | TERRITORY (4 bands, minimum-phase split) and STRAIGHT EDGE (5 bands, linear phase) — multiband dynamics (see Arsenal.hpp; the engine is Mult |

## `COMP_OPTO`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **Consigliere** | 2 | CONSIGLIERE and STONE COLD — light-cell levelers (see Arsenal.hpp). |
| **GlowLevel** | 11 | 19 GLOWLEVEL — optical-style leveling: two big knobs (COMPRESSION = how hard, GAIN = how loud) and no attack / release knobs on purpose — th |
| **OpticalComp** | 10 | 45 OPTICAL COMPRESSOR — the smooth light-cell sound with full control: THRESHOLD, RATIO (1.5:1 .. 12:1), ATTACK, RELEASE, KNEE (SOFT / MED / |

## `COMP_SPECTRAL`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **ImpactGuide** | 12 | 23 IMPACTGUIDE — spectral compressor: the signal is split into about a thousand frequency slices and each slice is turned down only when it  |

## `COMP_VARIMU`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **SlowBurn** | 7 | SLOW BURN and LONE WOLF — variable-mu tube limiters (see Arsenal.hpp). |

## `COMP_VCA`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **BusFoundry** | 18 | 21 BUSFOUNDRY — flexible bus dynamics (stepped VCA style): THRESHOLD, stepped ATTACK / RATIO / RELEASE (or a VARIABLE release), KNEE, DETECT |
| **MixBond** | 15 | 32 MIXBOND — stereo mix-bus glue: a linked VCA compressor with stepped ATTACK (0.1 .. 30 ms), RELEASE (0.1 .. 1.2 s or AUTO, which lengthens |
| **MoreDynamics** | 13 | Wave 7 dynamics: VCA COMP, PUNCH COMP, FOCUS BUS, DIODE BUS, GATE, MULTIBAND (see MoreDynamics.hpp). |
| **OldMoney** | 10 | OLD MONEY — the smooth all-purpose compressor (see Arsenal.hpp). THRESHOLD, RATIO 0.5..50 (under 1 = the loud parts get louder: upward expan |
| **VcaComp** | 10 | 52 VCA COMPRESSOR — the clean, accurate everyday compressor: smooth THRESHOLD, RATIO (1:1 .. 20:1), ATTACK (0.1 .. 30 ms), RELEASE (10 .. 50 |

## `DELAY_DIGITAL`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **EchoForge** | 23 | 25 ECHOFORGE — modulated character delay: two delay times (1..5000 ms; HOST, BPM or MS, with TAP), DUAL LINK, PING PONG with DIRECTION, per- |
| **SixShooter** | 23 | SIX SHOOTER — six-tap delay with per-tap EQ, a modulator and a filtered feedback path (see Hideout.hpp). One delay line per side (7 s). Each |
| **Space** | 17 | Reverbs and echoes: HALL, ROOM, PLATE, SPRING, TAPE ECHO, DIGITAL DELAY (see Space.hpp). |
| **StereoDelay** | 19 | 48 STEREO DELAY — a clean, precise stereo delay. TIME L / TIME R: with SYNC on, note values from 1/64 to 4 bars (straight, dotted, triplet)  |

## `DELAY_TAPE_BBD`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **BackAlley** | 15 | BACK ALLEY — lo-fi space: a worn echo and a spring or plate reverb, through the master filters (see Hideout.hpp). |
| **DeadDrop** | 20 | DEAD DROP — hybrid delay (see Hideout.hpp). One delay line per side (3.6 s + the modulation). The repeats go round through the filters, the  |
| **ReelAura** | 32 | 33 REELAURA — a full tape machine with its own tape echo. TAPE: input and output faders per side (INVERSE LINK: raising the input lowers the |
| **ReelMoney** | 15 | REEL MONEY — tube tape machine with a tape echo (see Garage.hpp). In order: INTO TAPE, the input tube stage (4x oversampled harmonics), then |
| **Space** | 17 | Reverbs and echoes: HALL, ROOM, PLATE, SPRING, TAPE ECHO, DIGITAL DELAY (see Space.hpp). |

## `DE_ESSER`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **DeEsser** | 8 | 43 DE-ESSER — turns down harsh S and T sounds only while they happen. The detector listens through a band-pass centred on FREQ (2..12 kHz);  |
| **DeEssers** | 11 | SILENCER, TIGHT LIPS and OMERTA — de-essers (see Arsenal.hpp). SILENCER and TIGHT LIPS listen through a filter at FREQ (HIGH-PASS, or BAND-P |
| **Tools** | 18 | DE-ESSER, STEREO WIDTH, CLIPPER, EXCITER, TRANSIENT (see Tools.hpp). |

## `DRUM_TOOL`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **AirEmber** | 7 | 39 AIREMBER — sparkle and clarity: an AIR shelf (AIR_GAIN 0..12 dB from AIR_FREQ 8..20 kHz) plus an EMBER exciter that grows gentle even har |
| **DrumKey** | 12 | 38 DRUMKEY — retunes the ring of a drum without touching the rest of the hit. A FOCUS band (FOCUS LOW .. FOCUS HIGH, 98..988 Hz, dragged on  |
| **HeavyHitter** | 6 | HEAVY HITTER — drum enhancer (see Garage.hpp). In order: SENSITIVITY, SNAP (a transient shaper: a fast and a slow follower; where the fast o |
| **HitContour** | 12 | 37 HITCONTOUR — detailed transient shaping for drums. Each hit is spotted when its quick level jumps over its slow level (SENSITIVITY: 0 = o |
| **ImpactCrown** | 18 | 35 IMPACTCROWN — a one-screen "make it hit harder" tool. INPUT gain with a sensitivity readout, then four enhancers, each with its own ENABL |
| **Kingpin** | 9 | KINGPIN — drum channel: one set of controls whose behaviour follows TYPE (see ToneShop.hpp). In order: the gate (KICK only), the compressor  |

## `EQ_CONSOLE`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **BusFoundry** | 18 | 21 BUSFOUNDRY — flexible bus dynamics (stepped VCA style): THRESHOLD, stepped ATTACK / RATIO / RELEASE (or a VARIABLE release), KNEE, DETECT |
| **Chairman** | 18 | THE CHAIRMAN — British-console channel: preamp, three-band EQ with a low cut, analog noise (see ToneShop.hpp). In order: INPUT and PHASE, th |
| **ConsoleEqs** | 27 | FOUNDRY, BOARDROOM (British console channel EQs) and MIDTOWN (tube midrange EQ): see Comeback.hpp. One engine runs all three. In order: pola |
| **SilkContour** | 24 | 18 SILKCONTOUR — broadband and midrange passive-style tone (two modules in series). BROADBAND: LOW BOOST and LOW ATTEN on one LOW FREQ (set  |

## `EQ_DYNAMIC`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **BandMotion** | 4 | 16 BANDMOTION — the precise dynamic EQ: six floating bands placed anywhere (they may overlap) plus HP / LP, each band in STEREO, MID or SIDE |
| **DynamicEq8** | 3 | 01 DYNAMIC EQ 8 — eight-band EQ where any band can move by itself when its range of the spectrum gets too loud (Down) or too quiet (Up). Sim |

## `EQ_GRAPHIC`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **ChannelMatrix** | 80 | 29 CHANNELMATRIX — a modular channel strip whose modules can be put in any order: PRE        saturation (ODD / EVEN / DENSE / EXTREME), HP a |
| **GraphicForge** | 14 | 17 GRAPHICFORGE — ten-band graphic EQ, 31 Hz .. 16 kHz, +-12 dB per fader, with proportional Q: a band gets narrower the harder it is pushed |

## `EQ_MS_FIELD`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **DoubleCross** | 17 | DOUBLE CROSS — mono to stereo by frequency-swept panning that always folds back to mono (see ToneShop.hpp). The middle is cut into 2048-samp |
| **DynamicEq8** | 3 | 01 DYNAMIC EQ 8 — eight-band EQ where any band can move by itself when its range of the spectrum gets too loud (Down) or too quiet (Up). Sim |
| **Middleman** | 6 | THE MIDDLEMAN — centre and sides faders; lows, highs and hits steered between them (see ToneShop.hpp). |
| **Sipa** | 21 | 10 S.I.P.A. — Stereo Image & Phase Architect: widen, narrow, rotate phase, fix polarity, make the lows mono, add air / harmonics / depth to  |

## `EQ_PARAMETRIC`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **Chairman** | 18 | THE CHAIRMAN — British-console channel: preamp, three-band EQ with a low cut, analog noise (see ToneShop.hpp). In order: INPUT and PHASE, th |
| **ConsoleCore** | 46 | 28 CONSOLECORE — a large-format console channel: INPUT (line and mic gain, analog THD, -20 dB pad, polarity, 18 dB/oct HP and 12 dB/oct LP,  |
| **DynamicEq8** | 3 | 01 DYNAMIC EQ 8 — eight-band EQ where any band can move by itself when its range of the spectrum gets too loud (Down) or too quiet (Up). Sim |
| **GraphicForge** | 14 | 17 GRAPHICFORGE — ten-band graphic EQ, 31 Hz .. 16 kHz, +-12 dB per fader, with proportional Q: a band gets narrower the harder it is pushed |
| **IirEqs** | 12 | TEN TOES, FOUR CORNERS, SMOOTH TALKER — minimum-phase band EQs with a left and a right set (see ToneShop.hpp). One engine for all three: per |
| **InsideMan** | 16 | INSIDE MAN — channel strip: gate / expander, compressor, four-band EQ, rotate, clip guard (see ToneShop.hpp). Signal: PHASE, then the EQ and |
| **ParametricEq** | 4 | 46 PARAMETRIC EQ — a clean, precise, colourless EQ: five bands (LOW 20..250 Hz, LOW MID 80..500 Hz, MID 250 Hz..2.5 kHz, HIGH MID 1..8 kHz,  |
| **SilkContour** | 24 | 18 SILKCONTOUR — broadband and midrange passive-style tone (two modules in series). BROADBAND: LOW BOOST and LOW ATTEN on one LOW FREQ (set  |
| **SweetSixteen** | 8 | SWEET SIXTEEN — sixteen-band maximizer with six EQ / priority bands (see Maximizers.hpp). The sound runs through the six-band EQ (GAIN; ordi |

## `GUITAR_AMP`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **BottomFeeder** | 21 | BOTTOM FEEDER — bass amp, DI and cabinet (see Garage.hpp). INPUT splits in two. The DI side: DI TONE (0 = untouched; up from there a growl l |
| **GrandLarceny** | 36 | GRAND LARCENY — electric grand piano (see Holdouts.hpp). A voice is a struck string pair and its pickup, as partials: for partial k of a not |
| **HotWire** | 19 | HOT WIRE — guitar amp head with cabinet pairs (see Garage.hpp). In order: INPUT, the GATE, the AMP's voicing and FOCUS, the preamp (CHANNEL  |
| **Hothead** | 1 | HOTHEAD — one-knob overdrive (see Garage.hpp). In order: a pedal's input coupling (a gentle low cut that rises with DRIVE), a mid push aroun |
| **Racket** | 59 | THE RACKET — the pedalboard, one pedal at a time (see Streets.hpp). Only the chosen pedal runs. A pedal change fades the sound out (5 ms), c |
| **Torch** | 15 | TORCH — guitar amp with two cabinet paths (see Streets.hpp). In order: INPUT; the amp (its voicing, the preamp and power stages 4x oversampl |

## `HARMONIZER`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **ChoirForge** | 23 | 12 CHOIRFORGE — eight harmony voices from one vocal. Each voice: its own interval (SEMITONES), scale steps (SCALE) or chord tone (CHORD) — o |
| **Wiseguys** | 8 | WISEGUYS — voice harmonizer: six PSOLA voices over the original (see Streets.hpp). The pitch is read from the left and right together. Each  |

## `LEVELER_RIDER`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **Consigliere** | 2 | CONSIGLIERE and STONE COLD — light-cell levelers (see Arsenal.hpp). |
| **FullHouse** | 11 | FULL HOUSE — loudness without squash: leveler, gate, lift the quiet, hold the loud (see Arsenal.hpp). In order: the LEVELER (very slow: anyt |
| **GlowLevel** | 11 | 19 GLOWLEVEL — optical-style leveling: two big knobs (COMPRESSION = how hard, GAIN = how loud) and no attack / release knobs on purpose — th |
| **LevelPilot** | 14 | 09 LEVELPILOT — automatic vocal leveling: a slow "hand on the fader" that rides the vocal toward a target level. No ratio, no squash (that i |
| **Riders** | 13 | WHEELMAN (vocal) and CHAUFFEUR (bass) — automatic level riders (see Arsenal.hpp). |

## `LIMITER_MASTER`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **BigShot** | 6 | BIG SHOT — one-band maximizer (see Maximizers.hpp). |
| **LastWord** | 11 | LAST WORD — one-band maximizer with input faders, release and ceiling domain (see Maximizers.hpp). |
| **MasterLimiter** | 16 | 44 MASTER LIMITER — the last plugin on a master: loud and safe, no peak over the CEILING. THRESHOLD pushes the level in, CEILING is the most |
| **PeakCitadel** | 20 | 34 PEAKCITADEL — a loudness maximizer: broadband (BASIC / ADVANCED) or five-band (MULTIBAND) lookahead peak limiting. THRESHOLD (L / R, link |
| **SweetSixteen** | 8 | SWEET SIXTEEN — sixteen-band maximizer with six EQ / priority bands (see Maximizers.hpp). The sound runs through the six-band EQ (GAIN; ordi |

## `LIMITER_TRUE_PEAK`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **Auditor** | 18 | THE AUDITOR — loudness meter with gain and a true-peak limiter (see Garage.hpp). The sound: GAIN, then (always delayed by kAuditorLatency, s |
| **Limiter** | 6 |  |
| **LoudnessMeter** | 2 | HEM THE ACCOUNTANT (see Tools.hpp): BS.1770 / EBU R128 loudness, loudness range, true peak, correlation. The audio passes through untouched. |
| **MasterLimiter** | 16 | 44 MASTER LIMITER — the last plugin on a master: loud and safe, no peak over the CEILING. THRESHOLD pushes the level in, CEILING is the most |
| **PeakCitadel** | 20 | 34 PEAKCITADEL — a loudness maximizer: broadband (BASIC / ADVANCED) or five-band (MULTIBAND) lookahead peak limiting. THRESHOLD (L / R, link |

## `LOFI_DEGRADER`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **BackAlley** | 15 | BACK ALLEY — lo-fi space: a worn echo and a spring or plate reverb, through the master filters (see Hideout.hpp). |
| **ColorFx** | 5 | Colour plug-ins: TUBE SAT, PREAMP, CASSETTE, VINYL, BIT CRUSHER, TRANSFORMER (see ColorFx.hpp). |
| **DeadDrop** | 20 | DEAD DROP — hybrid delay (see Hideout.hpp). One delay line per side (3.6 s + the modulation). The repeats go round through the filters, the  |
| **EchoForge** | 23 | 25 ECHOFORGE — modulated character delay: two delay times (1..5000 ms; HOST, BPM or MS, with TAP), DUAL LINK, PING PONG with DIRECTION, per- |
| **Lofi** | 15 | MIXTAPE (cassette deck), CRATE DIGGER (record player), SHREDDER (bits and sample rate down): see Comeback.hpp. These three are our own desig |
| **PawnShop** | 36 | PAWN SHOP — lo-fi box: DEVICE, SPACE, NOISE, MECHANICS and the master section (see Garage.hpp). In order: INPUT; DEVICE (the band of the SOU |

## `MASTER_CHAIN`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **MasterCouncil** | 25 | 36 MASTERCOUNCIL — a classic studio mastering chain in five modules, in this order: INPUT     gain, TAPE EQ (FLAT / NAB->IEC / IEC->NAB at 7 |

## `MODULATION_CHORUS`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **DepthMatrix** | 12 | 27 DEPTHMATRIX — a routable space workstation: four delays (DUAL ECHO, TRIGGER ECHO, SLAPBACK, ENSEMBLE) and four reverbs (PLATE, ROOM, HALL |
| **EchoForge** | 23 | 25 ECHOFORGE — modulated character delay: two delay times (1..5000 ms; HOST, BPM or MS, with TAP), DUAL LINK, PING PONG with DIRECTION, per- |
| **GrandLarceny** | 36 | GRAND LARCENY — electric grand piano (see Holdouts.hpp). A voice is a struck string pair and its pickup, as partials: for partial k of a not |
| **Hustle** | 15 | HUSTLE — one LFO driving tremolo, vibrato and pan (see Hideout.hpp). |
| **MotionField** | 39 | 26 MOTIONFIELD — a chorus -> delay -> reverb chain with a MORPH slider that sweeps any of eight controls at once between their own RANGE MIN |
| **Movement** | 20 | Modulation effects: CHORUS, FLANGER, PHASER, TREMOLO, ROTARY, AUTO FILTER (see Movement.hpp). |
| **Racket** | 59 | THE RACKET — the pedalboard, one pedal at a time (see Streets.hpp). Only the chosen pedal runs. A pedal change fades the sound out (5 ms), c |
| **Swerve** | 17 | SWERVE — flanger (see Hideout.hpp). Per side: a short delay line swept by an LFO around DELAY (DEPTH 100 % = from 0 up to twice DELAY). The  |
| **VoiceCircuit** | 47 | 04 VOICECIRCUIT — vocal resynthesis: the voice's formants (a 20-band vocoder per engine) imprinted on two synth engines that play the sung n |

## `MODULATION_FLANGE`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **Movement** | 20 | Modulation effects: CHORUS, FLANGER, PHASER, TREMOLO, ROTARY, AUTO FILTER (see Movement.hpp). |
| **Swerve** | 17 | SWERVE — flanger (see Hideout.hpp). Per side: a short delay line swept by an LFO around DELAY (DEPTH 100 % = from 0 up to twice DELAY). The  |

## `MODULATION_PHASE`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **ColdCase** | 32 | COLD CASE — swept notches with a feedback loop (see Hideout.hpp). The notch input (the track plus the loop's return, through LOW CUT) runs t |
| **DeadDrop** | 20 | DEAD DROP — hybrid delay (see Hideout.hpp). One delay line per side (3.6 s + the modulation). The repeats go round through the filters, the  |
| **GrandLarceny** | 36 | GRAND LARCENY — electric grand piano (see Holdouts.hpp). A voice is a struck string pair and its pickup, as partials: for partial k of a not |
| **IirEqs** | 12 | TEN TOES, FOUR CORNERS, SMOOTH TALKER — minimum-phase band EQs with a left and a right set (see ToneShop.hpp). One engine for all three: per |
| **Movement** | 20 | Modulation effects: CHORUS, FLANGER, PHASER, TREMOLO, ROTARY, AUTO FILTER (see Movement.hpp). |

## `MODULATION_TREMOLO`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **GrandLarceny** | 36 | GRAND LARCENY — electric grand piano (see Holdouts.hpp). A voice is a struck string pair and its pickup, as partials: for partial k of a not |
| **Hustle** | 15 | HUSTLE — one LFO driving tremolo, vibrato and pan (see Hideout.hpp). |
| **Movement** | 20 | Modulation effects: CHORUS, FLANGER, PHASER, TREMOLO, ROTARY, AUTO FILTER (see Movement.hpp). |

## `MONITORING`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **MonitorSphere** | 5 | 42 MONITORSPHERE — hear how a mix will translate, on headphones or one pair of monitors. MODE: BYPASS, NEARFIELD (small studio monitors), CL |

## `MULTIFX_SPACE`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **DepthMatrix** | 12 | 27 DEPTHMATRIX — a routable space workstation: four delays (DUAL ECHO, TRIGGER ECHO, SLAPBACK, ENSEMBLE) and four reverbs (PLATE, ROOM, HALL |
| **MotionField** | 39 | 26 MOTIONFIELD — a chorus -> delay -> reverb chain with a MORPH slider that sweeps any of eight controls at once between their own RANGE MIN |

## `PANNING_DISTANCE`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **DoubleCross** | 17 | DOUBLE CROSS — mono to stereo by frequency-swept panning that always folds back to mono (see ToneShop.hpp). The middle is cut into 2048-samp |
| **DriveBy** | 21 | DRIVE-BY — a sound passing by on a track (see Hideout.hpp). The source moves along a straight line that passes CLOSE metres in front of the  |
| **SafeHouse** | 8 | SAFE HOUSE — two speakers in a room, heard through your head (see Hideout.hpp). Each speaker sits at an angle from where you face (FRONT spr |
| **Speakeasy** | 25 | SPEAKEASY — a room and a distance (see Hideout.hpp). From ROOM SIZE (volume) the room's edge l = cbrt(V): the early reflections arrive from  |

## `PIANO_TOOL`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **GrandLarceny** | 36 | GRAND LARCENY — electric grand piano (see Holdouts.hpp). A voice is a struck string pair and its pickup, as partials: for partial k of a not |
| **Ivories** | 8 | IVORIES — piano tone: one PIANO knob, a soft stereo slap, a doubler (see ToneShop.hpp). |

## `PITCH_CORRECT`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **MadeMan** | 9 | MADE MAN — pitch correction for one voice (see Streets.hpp). The sung pitch at the moment being heard (the PSOLA input's pitch track, kLaten |
| **NoteForge** | 17 | 05 NOTEFORGE — real-time vocal pitch correction, natural to robotic. Its own engine (not the rack's MADE MAN / PitchKit): a McLeod NSDF dete |
| **ThroatShift** | 25 | 07 THROATSHIFT — creative pitch and formant shifting with movement (doubles, chipmunk, monster, robot FLATTEN). An effect, not a tuner (NOTE |

## `PITCH_FORMANT_FX`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **BodyDouble** | 16 | BODY DOUBLE — doubler: four voices, each late, detuned, wobbling and panned, with feedback (see Hideout.hpp). Each voice: its own delay line |
| **ChoirForge** | 23 | 12 CHOIRFORGE — eight harmony voices from one vocal. Each voice: its own interval (SEMITONES), scale steps (SCALE) or chord tone (CHORD) — o |
| **DrumKey** | 12 | 38 DRUMKEY — retunes the ring of a drum without touching the rest of the hit. A FOCUS band (FOCUS LOW .. FOCUS HIGH, 98..988 Hz, dragged on  |
| **GrandLarceny** | 36 | GRAND LARCENY — electric grand piano (see Holdouts.hpp). A voice is a struck string pair and its pickup, as partials: for partial k of a not |
| **Informant** | 24 | THE INFORMANT — vocoder with its own eight-voice synth, noise, morph EQ and a four-way mixer (see Hideout.hpp). The modulator (after PRESSUR |
| **MadeMan** | 9 | MADE MAN — pitch correction for one voice (see Streets.hpp). The sung pitch at the moment being heard (the PSOLA input's pitch track, kLaten |
| **NoteForge** | 17 | 05 NOTEFORGE — real-time vocal pitch correction, natural to robotic. Its own engine (not the rack's MADE MAN / PitchKit): a McLeod NSDF dete |
| **Promotion** | 5 | PROMOTION — pitch shifter (see Streets.hpp). Four grain shifters per side, one per MODE: SMOOTH (70 ms grains, for held notes), SYNC (55 ms) |
| **ThroatShift** | 25 | 07 THROATSHIFT — creative pitch and formant shifting with movement (doubles, chipmunk, monster, robot FLATTEN). An effect, not a tuner (NOTE |
| **VoiceCircuit** | 47 | 04 VOICECIRCUIT — vocal resynthesis: the voice's formants (a 20-band vocoder per engine) imprinted on two synth engines that play the sung n |
| **Wiseguys** | 8 | WISEGUYS — voice harmonizer: six PSOLA voices over the original (see Streets.hpp). The pitch is read from the left and right together. Each  |

## `RESONANCE_SUPPRESS`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **Fixer** | 2 | THE FIXER — three dynamic cuts: mud, harshness, fizz (see Hideout.hpp). |
| **ResonanceGuard** | 28 | 14 RESONANCEGUARD — finds and pushes down harsh ringing peaks only while they ring. A short-time spectrum (sqrt-Hann, 75 % overlap) is compa |

## `REVERB_ALGO`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **BackAlley** | 15 | BACK ALLEY — lo-fi space: a worn echo and a spring or plate reverb, through the master filters (see Hideout.hpp). |
| **BigHouse** | 20 | BIG HOUSE — reverb with twelve kinds of space (see Hideout.hpp). Input -> PRE-DELAY -> early reflections; the tail is fed the input and (DIF |
| **ChamberPlate** | 43 | 24 CHAMBERPLATE — two vintage ambience engines on one panel, run in series: CHAMBER: an echo-chamber model (a speaker playing into a hard ro |
| **Coil** | 10 | COIL — spring reverb (see Comeback.hpp). Each side runs the tank's two or three springs in parallel. A spring is a loop: a delay (its length |
| **DepthMatrix** | 12 | 27 DEPTHMATRIX — a routable space workstation: four delays (DUAL ECHO, TRIGGER ECHO, SLAPBACK, ENSEMBLE) and four reverbs (PLATE, ROOM, HALL |
| **DriveBy** | 21 | DRIVE-BY — a sound passing by on a track (see Hideout.hpp). The source moves along a straight line that passes CLOSE metres in front of the  |
| **Fingerprint** | 10 | FINGERPRINT — convolution reverb (see Holdouts.hpp). The impulse responses are made here, not recorded: for a room, the direct sound, early  |
| **GrandLarceny** | 36 | GRAND LARCENY — electric grand piano (see Holdouts.hpp). A voice is a struck string pair and its pickup, as partials: for partial k of a not |
| **HemReverb** | 15 | 47 REVERB — an all-purpose reverb with five room types, each its own design (not one engine with presets): HALL     six delay lines mixed th |
| **LeadSuite** | 6 | 11 LEADSUITE — a whole vocal chain on six faders: BASS, TREBLE, COMPRESS, REVERB, DELAY, PITCH (doubler). Each fader -10 .. +10 with three f |
| **MotionField** | 39 | 26 MOTIONFIELD — a chorus -> delay -> reverb chain with a MORPH slider that sweeps any of eight controls at once between their own RANGE MIN |
| **PawnShop** | 36 | PAWN SHOP — lo-fi box: DEVICE, SPACE, NOISE, MECHANICS and the master section (see Garage.hpp). In order: INPUT; DEVICE (the band of the SOU |
| **Space** | 17 | Reverbs and echoes: HALL, ROOM, PLATE, SPRING, TAPE ECHO, DIGITAL DELAY (see Space.hpp). |
| **Speakeasy** | 25 | SPEAKEASY — a room and a distance (see Hideout.hpp). From ROOM SIZE (volume) the room's edge l = cbrt(V): the early reflections arrive from  |
| **Strapped** | 6 | STRAPPED — guitar mix desk: mode voicing, re-amp, six coloured faders (see Hideout.hpp). Order: SENSITIVITY, the MODE's voicing EQ, RE-AMP ( |
| **VoiceCircuit** | 47 | 04 VOICECIRCUIT — vocal resynthesis: the voice's formants (a 20-band vocoder per engine) imprinted on two synth engines that play the sung n |

## `REVERB_CONV`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **Fingerprint** | 10 | FINGERPRINT — convolution reverb (see Holdouts.hpp). The impulse responses are made here, not recorded: for a room, the direct sound, early  |

## `REVERB_PLATE`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **BackAlley** | 15 | BACK ALLEY — lo-fi space: a worn echo and a spring or plate reverb, through the master filters (see Hideout.hpp). |
| **ChamberPlate** | 43 | 24 CHAMBERPLATE — two vintage ambience engines on one panel, run in series: CHAMBER: an echo-chamber model (a speaker playing into a hard ro |
| **DepthMatrix** | 12 | 27 DEPTHMATRIX — a routable space workstation: four delays (DUAL ECHO, TRIGGER ECHO, SLAPBACK, ENSEMBLE) and four reverbs (PLATE, ROOM, HALL |
| **Fingerprint** | 10 | FINGERPRINT — convolution reverb (see Holdouts.hpp). The impulse responses are made here, not recorded: for a room, the direct sound, early  |
| **HemReverb** | 15 | 47 REVERB — an all-purpose reverb with five room types, each its own design (not one engine with presets): HALL     six delay lines mixed th |
| **IirEqs** | 12 | TEN TOES, FOUR CORNERS, SMOOTH TALKER — minimum-phase band EQs with a left and a right set (see ToneShop.hpp). One engine for all three: per |
| **Space** | 17 | Reverbs and echoes: HALL, ROOM, PLATE, SPRING, TAPE ECHO, DIGITAL DELAY (see Space.hpp). |

## `REVERB_SPRING`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **Coil** | 10 | COIL — spring reverb (see Comeback.hpp). Each side runs the tank's two or three springs in parallel. A spring is a loop: a delay (its length |
| **Fingerprint** | 10 | FINGERPRINT — convolution reverb (see Holdouts.hpp). The impulse responses are made here, not recorded: for a room, the direct sound, early  |

## `ROOM_REMOVER`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **RoomEraser** | 7 | 41 ROOMERASER — takes the room off a recording while keeping the direct hit. A quick level follower is compared with a held peak level: righ |

## `SATURATION_COLOR`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **ColorFx** | 5 | Colour plug-ins: TUBE SAT, PREAMP, CASSETTE, VINYL, BIT CRUSHER, TRANSFORMER (see ColorFx.hpp). |
| **GoldChain** | 5 | GOLD CHAIN — one-knob tone: warmth, density and sheen that grow together (see ToneShop.hpp). |
| **GraphicForge** | 14 | 17 GRAPHICFORGE — ten-band graphic EQ, 31 Hz .. 16 kHz, +-12 dB per fader, with proportional Q: a band gets narrower the harder it is pushed |

## `SATURATION_TAPE`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **ReelAura** | 32 | 33 REELAURA — a full tape machine with its own tape echo. TAPE: input and output faders per side (INVERSE LINK: raising the input lowers the |
| **ReelMoney** | 15 | REEL MONEY — tube tape machine with a tape echo (see Garage.hpp). In order: INTO TAPE, the input tube stage (4x oversampled harmonics), then |

## `SATURATION_TUBE`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **Chairman** | 18 | THE CHAIRMAN — British-console channel: preamp, three-band EQ with a low cut, analog noise (see ToneShop.hpp). In order: INPUT and PHASE, th |
| **ColorFx** | 5 | Colour plug-ins: TUBE SAT, PREAMP, CASSETTE, VINYL, BIT CRUSHER, TRANSFORMER (see ColorFx.hpp). |
| **EmberStrip** | 18 | 31 EMBERSTRIP — a warm tube channel: INPUT (polarity, HP OFF / 60 / 110 Hz, SENSITIVITY into the tube, DRIVE), TONE (switchable bass shelf,  |
| **Hothead** | 1 | HOTHEAD — one-knob overdrive (see Garage.hpp). In order: a pedal's input coupling (a gentle low cut that rises with DRIVE), a mid push aroun |
| **TubePreamp** | 12 | 51 TUBE PREAMP — a tube amp stage you pick and drive, with an amp-style tone section. GAIN (-20..+40 dB) sets how hot the tube is hit; DRIVE |

## `STEREO_IMAGER`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **BodyDouble** | 16 | BODY DOUBLE — doubler: four voices, each late, detuned, wobbling and panned, with feedback (see Hideout.hpp). Each voice: its own delay line |
| **DoubleCross** | 17 | DOUBLE CROSS — mono to stereo by frequency-swept panning that always folds back to mono (see ToneShop.hpp). The middle is cut into 2048-samp |
| **ImpactCrown** | 18 | 35 IMPACTCROWN — a one-screen "make it hit harder" tool. INPUT gain with a sensitivity readout, then four enhancers, each with its own ENABL |
| **Ivories** | 8 | IVORIES — piano tone: one PIANO knob, a soft stereo slap, a doubler (see ToneShop.hpp). |
| **LeadSuite** | 6 | 11 LEADSUITE — a whole vocal chain on six faders: BASS, TREBLE, COMPRESS, REVERB, DELAY, PITCH (doubler). Each fader -10 .. +10 with three f |
| **Sipa** | 21 | 10 S.I.P.A. — Stereo Image & Phase Architect: widen, narrow, rotate phase, fix polarity, make the lows mono, add air / harmonics / depth to  |
| **Vpra** | 26 | 02 V.P.R.A. — Vocal Presence & Resonance Architect. One screen for a vocal's tone: fixed vocal-voiced tone knobs, one resonance band (static |

## `SUB_BASS_TOOL`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **Bass** | 30 | LOW RIDER, UNDERTOW, DEEP POCKETS, LOW PROFILE — the low-end makers (see ToneShop.hpp). Two engines. The octave engine (LOW RIDER, UNDERTOW) |
| **BassBeacon** | 10 | 40 BASSBEACON — bass that reads on small speakers. SUB_GAIN lifts the low end around FREQ (30..120 Hz); HARMONICS grows 2nd and 3rd harmonic |
| **Specialty** | 11 | SUB, BASS TIGHTENER, VOCAL STRIP (see Specialty.hpp). |
| **SubArchitect** | 28 | 03 SUB-BASS & 808 ARCHITECT — builds the low end of an 808 or bass: a real sub one octave BELOW the note (a tracked sine, or an octave divid |
| **VoicePress** | 8 | 13 VOICEPRESS — vocal dynamics on three controls: GATE (downward expander for the noise between lines), COMPRESSION (one fader: lowers the t |

## `TRANSIENT_DESIGNER`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **HeavyHitter** | 6 | HEAVY HITTER — drum enhancer (see Garage.hpp). In order: SENSITIVITY, SNAP (a transient shaper: a fast and a slow follower; where the fast o |
| **HitContour** | 12 | 37 HITCONTOUR — detailed transient shaping for drums. Each hit is spotted when its quick level jumps over its slow level (SENSITIVITY: 0 = o |
| **Knockout** | 11 | KNOCKOUT — transient designer (see Arsenal.hpp). |
| **Transients** | 8 | HAYMAKER (one band) and FOUR KINGS (four bands) — transient shapers (see Arsenal.hpp). A transient is the level jumping faster than DURATION |

## `TUNER`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **Snitch** | 1 | THE SNITCH — tuner (see Streets.hpp). The pitch comes from a YIN detector. MODE says which notes count (a preset of the twelve, or MY NOTES: |
| **ThroatShift** | 25 | 07 THROATSHIFT — creative pitch and formant shifting with movement (doubles, chipmunk, monster, robot FLATTEN). An effect, not a tuner (NOTE |

## `UNCLASSIFIED`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **Backbone** | 3 | BACKBONE — two-fader loudness: lifts the quiet parts and holds the loud ones (see Arsenal.hpp). LOW LEVEL 0..48 dB: how much the quiet parts |
| **Breathless** | 7 | BREATHLESS — finds breaths between the words and turns them down (see Arsenal.hpp). |
| **BusGlue** | 8 |  |
| **Clone** | 8 | THE MOLD and THE FORGER — the EQ cloner (see Clone.hpp). THE MOLD's test signal is a multisine: every FFT bin from 20 Hz to 20 kHz of an 819 |
| **Cutthroat** | 3 | CUTTHROAT (high-pass + low-pass, left and right sets) and TUNNEL VISION (one-knob filter) (see ToneShop.hpp). Both glide: the frequencies mo |
| **EliteEq** | 13 |  |
| **Heavyweight** | 13 | HEAVYWEIGHT — punchy compressor with an analog stage (see Arsenal.hpp). |
| **HighRoller** | 8 | HIGH ROLLER — five-band parallel enhancer: a processed copy per band mixed with the untouched sound (see ToneShop.hpp). |
| **Switchblade** | 30 | SWITCHBLADE — the channel compander: compressor / expander, gate / expander, filter (see Arsenal.hpp). |
| **TommyGun** | 5 | TOMMY GUN — one-knob tempo pump (see Arsenal.hpp). |
| **TubeEq** | 12 |  |

## `UTILITY`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **AirEmber** | 7 | 39 AIREMBER — sparkle and clarity: an AIR shelf (AIR_GAIN 0..12 dB from AIR_FREQ 8..20 kHz) plus an EMBER exciter that grows gentle even har |
| **Bass** | 30 | LOW RIDER, UNDERTOW, DEEP POCKETS, LOW PROFILE — the low-end makers (see ToneShop.hpp). Two engines. The octave engine (LOW RIDER, UNDERTOW) |
| **Chairman** | 18 | THE CHAIRMAN — British-console channel: preamp, three-band EQ with a low cut, analog noise (see ToneShop.hpp). In order: INPUT and PHASE, th |
| **ChannelMatrix** | 80 | 29 CHANNELMATRIX — a modular channel strip whose modules can be put in any order: PRE        saturation (ODD / EVEN / DENSE / EXTREME), HP a |
| **DrumKey** | 12 | 38 DRUMKEY — retunes the ring of a drum without touching the rest of the hit. A FOCUS band (FOCUS LOW .. FOCUS HIGH, 98..988 Hz, dragged on  |
| **GlowLevel** | 11 | 19 GLOWLEVEL — optical-style leveling: two big knobs (COMPRESSION = how hard, GAIN = how loud) and no attack / release knobs on purpose — th |
| **IirEqs** | 12 | TEN TOES, FOUR CORNERS, SMOOTH TALKER — minimum-phase band EQs with a left and a right set (see ToneShop.hpp). One engine for all three: per |
| **ImpactCrown** | 18 | 35 IMPACTCROWN — a one-screen "make it hit harder" tool. INPUT gain with a sensitivity readout, then four enhancers, each with its own ENABL |
| **IronFist** | 15 | IRON FIST — input-driven console channel compressor + limiter, de-ess, analog iron (see Arsenal.hpp). |
| **LevelPilot** | 14 | 09 LEVELPILOT — automatic vocal leveling: a slow "hand on the fader" that rides the vocal toward a target level. No ratio, no squash (that i |
| **MixBond** | 15 | 32 MIXBOND — stereo mix-bus glue: a linked VCA compressor with stepped ATTACK (0.1 .. 30 ms), RELEASE (0.1 .. 1.2 s or AUTO, which lengthens |
| **OldMoney** | 10 | OLD MONEY — the smooth all-purpose compressor (see Arsenal.hpp). THRESHOLD, RATIO 0.5..50 (under 1 = the loud parts get louder: upward expan |
| **QuickDraw** | 12 | QUICK DRAW — the fast transistor (FET) limiting amplifier (see Arsenal.hpp). INPUT drives the signal into the FET stage (more input = more l |
| **ResonanceGuard** | 28 | 14 RESONANCEGUARD — finds and pushes down harsh ringing peaks only while they ring. A short-time spectrum (sqrt-Hann, 75 % overlap) is compa |
| **Setup** | 30 | THE SETUP — a filter played by an LFO, a step sequencer and an envelope follower, with a delay (see ToneShop.hpp). Per sample: INPUT; the mo |
| **SilkContour** | 24 | 18 SILKCONTOUR — broadband and midrange passive-style tone (two modules in series). BROADBAND: LOW BOOST and LOW ATTEN on one LOW FREQ (set  |
| **Sipa** | 21 | 10 S.I.P.A. — Stereo Image & Phase Architect: widen, narrow, rotate phase, fix polarity, make the lows mono, add air / harmonics / depth to  |
| **StrikeClamp** | 14 | 20 STRIKECLAMP — fast character compression (FET style): INPUT drives the signal into a fixed threshold, ATTACK 1..7 and RELEASE 1..7 where  |
| **SubArchitect** | 28 | 03 SUB-BASS & 808 ARCHITECT — builds the low end of an 808 or bass: a real sub one octave BELOW the note (a tracked sine, or an octave divid |
| **Tape** | 8 |  |
| **Territory** | 13 | TERRITORY (4 bands, minimum-phase split) and STRAIGHT EDGE (5 bands, linear phase) — multiband dynamics (see Arsenal.hpp; the engine is Mult |
| **Tools** | 18 | DE-ESSER, STEREO WIDTH, CLIPPER, EXCITER, TRANSIENT (see Tools.hpp). |
| **Transients** | 8 | HAYMAKER (one band) and FOUR KINGS (four bands) — transient shapers (see Arsenal.hpp). A transient is the level jumping faster than DURATION |

## `VOCAL_NR`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **Restorer** | 8 |  |
| **VoiceVeil** | 6 | 08 VOICEVEIL — vocal noise reduction (hum, hiss, room tone, fans) with classical DSP: a short-time spectrum (sqrt-Hann, 75 % overlap), a per |
| **VoxKit** | 17 | MOUTHPIECE, SLINGER and STREET TEAM — the voice and guitar dynamics and the channel (see Hideout.hpp). |

## `VOCAL_STRIP`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **LeadSuite** | 6 | 11 LEADSUITE — a whole vocal chain on six faders: BASS, TREBLE, COMPRESS, REVERB, DELAY, PITCH (doubler). Each fader -10 .. +10 with three f |
| **LevelPilot** | 14 | 09 LEVELPILOT — automatic vocal leveling: a slow "hand on the fader" that rides the vocal toward a target level. No ratio, no squash (that i |
| **Specialty** | 11 | SUB, BASS TIGHTENER, VOCAL STRIP (see Specialty.hpp). |
| **VoicePress** | 8 | 13 VOICEPRESS — vocal dynamics on three controls: GATE (downward expander for the noise between lines), COMPRESSION (one fader: lowers the t |
| **VoiceVeil** | 6 | 08 VOICEVEIL — vocal noise reduction (hum, hiss, room tone, fans) with classical DSP: a short-time spectrum (sqrt-Hann, 75 % overlap), a per |
| **Vpra** | 26 | 02 V.P.R.A. — Vocal Presence & Resonance Architect. One screen for a vocal's tone: fixed vocal-voiced tone knobs, one resonance band (static |

## `VOCODER`

| Plugin | Params | One-line |
|:-------|------:|:---------|
| **Informant** | 24 | THE INFORMANT — vocoder with its own eight-voice synth, noise, morph EQ and a four-way mixer (see Hideout.hpp). The modulator (after PRESSUR |
| **VoiceCircuit** | 47 | 04 VOICECIRCUIT — vocal resynthesis: the voice's formants (a 20-band vocoder per engine) imprinted on two synth engines that play the sung n |
