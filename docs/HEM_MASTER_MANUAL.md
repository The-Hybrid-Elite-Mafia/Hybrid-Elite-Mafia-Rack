# HEM Master Manual

Producer-plain reference for every HEM plugin in the Elite Rack.
All ParamID numbers, ranges and meter scales below were extracted *directly* from the C++
source by `tools/hem_gatekeeper.py` - they are the real wiring, not hand-copied.

- Plugins documented: **131**
- Parameters documented: **2018**
- Meters documented: **380**

## Master Signal Chain & Gain Staging

Recommended per-source chain order (top to bottom in your DAW):

1. **Cleanup / noise reduction** (Streets - *Witness*, *Snitch*, *Promotion*)
2. **Pitch / tuning** (Streets pitch kit, Specialty)
3. **Subtractive EQ** (Tone - *Elite EQ*, *Cutthroat*, *Middleman*)
4. **Compression** (Arsenal - *Backbone*, *Knockout*, *IronFist*, *Consigliere*)
5. **Saturation / tone** (Tone - *GoldChain*, *Hothead*, *Reel Money*)
6. **Spatial / reverb / delay** (Hideout - *Big House*, *Safe House*, *Dead Drop*)
7. **Stereo imaging** (Staging - *Stereo Delay*, *Mix Bond*)
8. **Master limiter / loudness** (Maxim - *Last Word*, *Sweet Sixteen*, *Big Shot*)

Target numbers:
- Tracking nominal: **-18 dBFS RMS**
- Streaming master: **-14 LUFS integrated**, **-1.0 dBTP ceiling**
- Bypass rule: every plugin must null-test to **0.0 dB delta** when its wet/mix is at 0%.

## Arsenal - Dynamics / Compression

### Backbone

- ParamID count: **3**, Meters: **3**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `lowlevel` | Quiet Up | dB | 0.0 | 48.0 | 0.0 | Linear |
| 1 `highlevel` | Loud Down | dB | -48.0 | 0.0 | 0.0 | Linear |
| 2 `output` | Output | dB | -48.0 | 0.0 | 0.0 | Linear |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| CUT | dB | -48.0 | 0.0 |
| BOOST | dB | 0.0 | 48.0 |
| OUTPUT | dBFS | -60.0 | 3.0 |

**Producer sweet-spot starting numbers**

| Context | Quiet Up | Loud Down | Output |
|:--------|:-----|:-----|:-----|
| Vocals | 0.0 dB | 0.0 dB | 0.0 dB |
| 808/Bass | 0.0 dB | 0.0 dB | 0.0 dB |
| Acoustic | 0.0 dB | 0.0 dB | 0.0 dB |
| Master | 0.0 dB | 0.0 dB | -0.3 dB |

### Breathless

- ParamID count: **7**, Meters: **2**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `sensitivity` | Sensitivity | % | 0.0 | 100.0 | 50.0 | Linear |
| 1 `levelgate` | Level Gate | dB | -64.0 | 0.0 | -30.0 | Linear |
| 2 `reduction` | Reduction | dB | -80.0 | 0.0 | -80.0 | Linear |
| 3 `fadeout` | Soft End | ms | 0.1 | 200.0 | 5.0 | Log |
| 4 `fadein` | Soft Start | ms | 0.1 | 200.0 | 5.0 | Log |
| 5 `roomtone` | Room Floor | - | 0.0 | 1.0 | 0.0 | Toggle |
| 6 `listen` | Listen | - | 0.0 | 1.0 | 0.0 | Choice |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| LEVEL | dB | -80.0 | 0.0 |
| REDUCTION | dB | -60.0 | 0.0 |

**Producer sweet-spot starting numbers**

| Context | Sensitivity | Level Gate | Reduction | Soft End |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 50.0 % | -30.0 dB | -80.0 dB | 5.0 ms |
| 808/Bass | 50.0 % | -30.0 dB | -80.0 dB | 5.0 ms |
| Acoustic | 50.0 % | -30.0 dB | -80.0 dB | 5.0 ms |
| Master | 50.0 % | -30.0 dB | -80.0 dB | 5.0 ms |

### Consigliere

- ParamID count: **2**, Meters: **2**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `gain` | Gain | - | 0.0 | 100.0 | 0.0 | Linear |
| 1 `peakreduction` | Squeeze | - | 0.0 | 100.0 | 30.0 | Linear |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| INPUT | VU | -20.0 | 3.0 |
| OUTPUT | VU | -20.0 | 3.0 |

**Producer sweet-spot starting numbers**

| Context | Gain | Squeeze |
|:--------|:-----|:-----|
| Vocals | 0.0 | 30.0 |
| 808/Bass | 0.0 | 30.0 |
| Acoustic | 0.0 | 30.0 |
| Master | 0.0 | 30.0 |

### DeEssers

- ParamID count: **11**, Meters: **3**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `threshold` | Threshold | dB | -60.0 | 0.0 | 0.0 | Linear |
| 1 `freq` | Frequency | Hz | 2000.0 | 16000.0 | 5506.0 | Log |
| 2 `audio` | Audio | - | 0.0 | 1.0 | 0.0 | Choice |
| 3 `sidechain` | Sidechain | - | 0.0 | 1.0 | 0.0 | Choice |
| 4 `monitor` | Monitor | - | 0.0 | 1.0 | 0.0 | Choice |
| 5 `range` | Range | dB | -48.0 | 0.0 | 0.0 | Linear |
| 6 `filter` | Sidechain | - | 0.0 | 1.0 | 0.0 | Choice |
| 7 `mode` | Mode | - | 0.0 | 1.0 | 0.0 | Choice |
| 8 `listen` | Listen | - | 0.0 | 1.0 | 0.0 | Toggle |
| 9 `width` | Catch Width | % | 0.0 | 100.0 | 50.0 | Linear |
| 10 `lookahead` | Lookahead | - | 0.0 | 1.0 | 1.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| ENERGY | dB | -60.0 | 0.0 |
| MOST OFF | dB | -40.0 | 0.0 |
| OUTPUT | dBFS | -60.0 | 3.0 |

**Producer sweet-spot starting numbers**

| Context | Threshold | Frequency | Audio | Sidechain |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | -18 dB | 120 Hz / 3 kHz / 10 kHz | 0.0 | 0.0 |
| 808/Bass | -14 dB | 40 Hz / 80 Hz / 2 kHz | 0.0 | 0.0 |
| Acoustic | -22 dB | 80 Hz / 1.2 kHz / 8 kHz | 0.0 | 0.0 |
| Master | -9 dB | 60 Hz / 300 Hz / 8 kHz | 0.0 | 0.0 |

### FullHouse

- ParamID count: **11**, Meters: **4**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `gateon` | Gate On | - | 0.0 | 1.0 | 0.0 | Toggle |
| 1 `gate` | Gate | dB | -96.0 | 0.0 | -60.0 | Linear |
| 2 `lowon` | Low Level On | - | 0.0 | 1.0 | 1.0 | Toggle |
| 3 `lowthreshold` | Low Threshold | dB | -96.0 | 0.0 | -40.0 | Linear |
| 4 `lowgain` | Low Gain | dB | 0.0 | 48.0 | 0.0 | Linear |
| 5 `leveleron` | Evener On | - | 0.0 | 1.0 | 0.0 | Toggle |
| 6 `leveler` | Evener | dB | -48.0 | 0.0 | -12.0 | Linear |
| 7 `levelermode` | Evener Release | - | 0.0 | 1.0 | 0.0 | Choice |
| 8 `highon` | High Level On | - | 0.0 | 1.0 | 1.0 | Toggle |
| 9 `highthreshold` | High Threshold | dB | -48.0 | 0.0 | 0.0 | Linear |
| 10 `highgain` | High Gain | dB | -48.0 | 0.0 | 0.0 | Linear |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| ENERGY | dB | -96.0 | 0.0 |
| LOW GAIN | dB | 0.0 | 48.0 |
| HIGH | dB | -48.0 | 0.0 |
| OUTPUT | dBFS | -60.0 | 3.0 |

**Producer sweet-spot starting numbers**

| Context | Gate On | Gate | Low Level On | Low Threshold |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 | -60.0 dB | 1.0 | -18 dB |
| 808/Bass | 0.0 | -60.0 dB | 1.0 | -14 dB |
| Acoustic | 0.0 | -60.0 dB | 1.0 | -22 dB |
| Master | 0.0 | -60.0 dB | 1.0 | -9 dB |

### Heavyweight

- ParamID count: **13**, Meters: **2**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `threshold` | Threshold | dB | -48.0 | 0.0 | -18.0 | Linear |
| 1 `ratio` | Ratio | :1 | 1.0 | 50.0 | 3.0 | Log |
| 2 `attack` | Attack | ms | 0.5 | 100.0 | 7.0 | Log |
| 3 `punch` | Snap | - | 0.0 | 30.0 | 1.0 | Linear |
| 4 `release` | Release | ms | 3.0 | 3000.0 | 100.0 | Log |
| 5 `sync` | Release Sync | - | 0.0 | 2.0 | 0.0 | Choice |
| 6 `note` | Release Note | - | 0.0 | 7.0 | 3.0 | Choice |
| 7 `bpm` | BPM | BPM | 30.0 | 300.0 | 120.0 | Linear |
| 8 `analog` | Vintage | - | 0.0 | 4.0 | 0.0 | Choice |
| 9 `limiter` | Limiter | - | 0.0 | 1.0 | 0.0 | Toggle |
| 10 `mix` | Mix | % | 0.0 | 100.0 | 0.0 | Linear |
| 11 `output` | Output | dB | -18.0 | 18.0 | 0.0 | Linear |
| 12 `meter` | Meter | - | 0.0 | 2.0 | 1.0 | Choice |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| INPUT | VU | -20.0 | 3.0 |
| OUTPUT | VU | -20.0 | 3.0 |

**Producer sweet-spot starting numbers**

| Context | Threshold | Ratio | Attack | Snap |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | -18 dB | 3.0 :1 | 8 ms | 1.0 |
| 808/Bass | -14 dB | 3.0 :1 | 25 ms | 1.0 |
| Acoustic | -22 dB | 3.0 :1 | 15 ms | 1.0 |
| Master | -9 dB | 3.0 :1 | 30 ms | 1.0 |

### IronFist

- ParamID count: **15**, Meters: **2**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `input` | Input | dB | -24.0 | 18.0 | -15.0 | Linear |
| 1 `output` | Output | dB | -18.0 | 18.0 | 15.0 | Linear |
| 2 `meter` | Meter | - | 0.0 | 2.0 | 1.0 | Choice |
| 3 `analog` | Vintage | - | 0.0 | 3.0 | 0.0 | Choice |
| 4 `compress` | Compress | - | 0.0 | 1.0 | 1.0 | Toggle |
| 5 `ratio` | Ratio | - | 0.0 | 4.0 | 2.0 | Choice |
| 6 `release` | Release | - | 0.0 | 3.0 | 3.0 | Choice |
| 7 `deess` | De-Ess | - | 0.0 | 1.0 | 0.0 | Toggle |
| 8 `limiter` | Limiter | - | 0.0 | 1.0 | 0.0 | Toggle |
| 9 `limitlevel` | Limit At | dBu | 4.0 | 12.0 | 8.0 | Linear |
| 10 `limitattack` | Limit Attack | us | 1.0 | 1000.0 | 100.0 | Log |
| 11 `limitrelease` | Limit Release | - | 0.0 | 3.0 | 3.0 | Choice |
| 12 `automakeup` | Auto Makeup | - | 0.0 | 1.0 | 0.0 | Toggle |
| 13 `mix` | Mix | % | 0.0 | 100.0 | 0.0 | Linear |
| 14 `trim` | Trim | dB | -18.0 | 18.0 | 0.0 | Linear |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| INPUT | VU | -20.0 | 3.0 |
| OUTPUT | VU | -20.0 | 3.0 |

**Producer sweet-spot starting numbers**

| Context | Input | Output | Meter | Vintage |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | -15.0 dB | 0.0 dB | 1.0 | 0.0 |
| 808/Bass | -15.0 dB | 0.0 dB | 1.0 | 0.0 |
| Acoustic | -15.0 dB | 0.0 dB | 1.0 | 0.0 |
| Master | -15.0 dB | -0.3 dB | 1.0 | 0.0 |

### Knockout

- ParamID count: **11**, Meters: **0**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `attack` | Attack | % | -100.0 | 100.0 | 0.0 | Linear |
| 1 `attacksens` | Attack Pickup | % | 0.0 | 100.0 | 50.0 | Linear |
| 2 `attacktime` | Attack Length | ms | 0.5 | 500.0 | 20.0 | Log |
| 3 `attackshape` | Attack Curve | - | 0.0 | 2.0 | 1.0 | Choice |
| 4 `sustain` | Sustain | % | -100.0 | 100.0 | 0.0 | Linear |
| 5 `sustainsens` | Sustain Pickup | % | 0.0 | 100.0 | 50.0 | Linear |
| 6 `sustaintime` | Sustain Length | ms | 30.0 | 1000.0 | 200.0 | Log |
| 7 `sustainshape` | Sustain Curve | - | 0.0 | 2.0 | 0.0 | Choice |
| 8 `guard` | Safety | - | 0.0 | 2.0 | 1.0 | Choice |
| 9 `mix` | Mix | % | 0.0 | 100.0 | 0.0 | Linear |
| 10 `output` | Output | dB | -24.0 | 24.0 | 0.0 | Linear |

**Producer sweet-spot starting numbers**

| Context | Attack | Attack Pickup | Attack Length | Attack Curve |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 % | 50.0 % | 8 ms | 1.0 |
| 808/Bass | 0.0 % | 50.0 % | 25 ms | 1.0 |
| Acoustic | 0.0 % | 50.0 % | 15 ms | 1.0 |
| Master | 0.0 % | 50.0 % | 30 ms | 1.0 |

### OldMoney

- ParamID count: **10**, Meters: **3**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `threshold` | Threshold | dB | -60.0 | 0.0 | -20.0 | Linear |
| 1 `ratio` | Ratio | :1 | 0.5 | 50.0 | 1.0 | Log |
| 2 `attack` | Attack | ms | 0.5 | 500.0 | 16.0 | Log |
| 3 `release` | Release | ms | 5.0 | 5000.0 | 160.0 | Log |
| 4 `releasemode` | Release Mode | - | 0.0 | 1.0 | 0.0 | Choice |
| 5 `behavior` | Let-Go | - | 0.0 | 1.0 | 0.0 | Choice |
| 6 `character` | Color | - | 0.0 | 1.0 | 0.0 | Choice |
| 7 `output` | Output | dB | -30.0 | 30.0 | 0.0 | Linear |
| 8 `mix` | Mix | % | 0.0 | 100.0 | 0.0 | Linear |
| 9 `trim` | Trim | dB | -18.0 | 18.0 | 0.0 | Linear |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| INPUT | dBFS | -60.0 | 3.0 |
| OUTPUT | dBFS | -60.0 | 3.0 |
| LIMITER | dB | -20.0 | 0.0 |

**Producer sweet-spot starting numbers**

| Context | Threshold | Ratio | Attack | Release |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | -18 dB | 1.0 :1 | 8 ms | 120 ms |
| 808/Bass | -14 dB | 1.0 :1 | 25 ms | 180 ms |
| Acoustic | -22 dB | 1.0 :1 | 15 ms | 150 ms |
| Master | -9 dB | 1.0 :1 | 30 ms | 250 ms |

### QuickDraw

- ParamID count: **12**, Meters: **2**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `input` | Input | dB | -60.0 | 0.0 | -48.0 | Linear |
| 1 `output` | Output | dB | -60.0 | 12.0 | 0.0 | Linear |
| 2 `attack` | Attack | /10 | 1.0 | 7.0 | 3.0 | Linear |
| 3 `release` | Release | /10 | 1.0 | 7.0 | 4.0 | Linear |
| 4 `ratio` | Ratio | - | 0.0 | 4.0 | 0.0 | Choice |
| 5 `compress` | Compress | - | 0.0 | 1.0 | 1.0 | Toggle |
| 6 `revision` | Era | - | 0.0 | 1.0 | 0.0 | Choice |
| 7 `automakeup` | Auto Makeup | - | 0.0 | 1.0 | 0.0 | Toggle |
| 8 `analog` | Hum | - | 0.0 | 2.0 | 0.0 | Choice |
| 9 `meter` | Meter | - | 0.0 | 2.0 | 1.0 | Choice |
| 10 `mix` | Mix | % | 0.0 | 100.0 | 0.0 | Linear |
| 11 `trim` | Trim | dB | -18.0 | 18.0 | 0.0 | Linear |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| INPUT | VU | -20.0 | 3.0 |
| OUTPUT | VU | -20.0 | 3.0 |

**Producer sweet-spot starting numbers**

| Context | Input | Output | Attack | Release |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | -48.0 dB | 0.0 dB | 3.0 /10 | 4.0 /10 |
| 808/Bass | -48.0 dB | 0.0 dB | 3.0 /10 | 4.0 /10 |
| Acoustic | -48.0 dB | 0.0 dB | 3.0 /10 | 4.0 /10 |
| Master | -48.0 dB | -0.3 dB | 3.0 /10 | 4.0 /10 |

### Riders

- ParamID count: **13**, Meters: **1**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `target` | Target | dB | -42.0 | 0.0 | -21.0 | Linear |
| 1 `sensitivity` | Voice Pickup | dB | -12.0 | 12.0 | 0.0 | Linear |
| 2 `attack` | Attack | - | 0.0 | 1.0 | 0.0 | Choice |
| 3 `rangemin` | Lowest Ride | dB | -12.0 | 11.0 | 0.0 | Linear |
| 4 `rangemax` | Highest Ride | dB | -11.0 | 12.0 | 0.0 | Linear |
| 5 `idle` | Rest Point | dB | -12.0 | 12.0 | 0.0 | Linear |
| 6 `live` | Stage | - | 0.0 | 1.0 | 0.0 | Toggle |
| 7 `spill` | Bleed Floor | dB | -48.0 | -12.0 | -30.0 | Linear |
| 8 `output` | Output | dB | -12.0 | 12.0 | 0.0 | Linear |
| 9 `notesens` | Note Pickup | % | 0.0 | 100.0 | 50.0 | Linear |
| 10 `response` | Speed | - | 0.0 | 1.0 | 1.0 | Choice |
| 11 `ignorespill` | Ignore Bleed | dB | -50.0 | -3.0 | -40.0 | Linear |
| 12 `ignoreartifacts` | Ignore Clicks | % | 0.0 | 100.0 | 50.0 | Linear |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| LEVEL | dB | -70.0 | 0.0 |

**Producer sweet-spot starting numbers**

| Context | Target | Voice Pickup | Attack | Lowest Ride |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | -21.0 dB | 0.0 dB | 0.0 | 0.0 dB |
| 808/Bass | -21.0 dB | 0.0 dB | 0.0 | 0.0 dB |
| Acoustic | -21.0 dB | 0.0 dB | 0.0 | 0.0 dB |
| Master | -21.0 dB | 0.0 dB | 0.0 | 0.0 dB |

### SlowBurn

- ParamID count: **7**, Meters: **0**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `input` | Input | dB | -20.0 | 0.0 | -14.0 | Linear |
| 1 `threshold` | Threshold | /10 | 0.0 | 10.0 | 0.0 | Linear |
| 2 `time` | Timing | - | 0.0 | 5.0 | 0.0 | Choice |
| 3 `link` | Link | - | 0.0 | 2.0 | 1.0 | Choice |
| 4 `mains` | Hum | - | 0.0 | 2.0 | 0.0 | Choice |
| 5 `compress` | Compress | - | 0.0 | 1.0 | 0.0 | Toggle |
| 6 `output` | Output | dB | -18.0 | 18.0 | 0.0 | Linear |

**Producer sweet-spot starting numbers**

| Context | Input | Threshold | Timing | Link |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | -14.0 dB | 0.0 /10 | 0.0 | 1.0 |
| 808/Bass | -14.0 dB | 0.0 /10 | 0.0 | 1.0 |
| Acoustic | -14.0 dB | 0.0 /10 | 0.0 | 1.0 |
| Master | -14.0 dB | 0.0 /10 | 0.0 | 1.0 |

### Switchblade

- ParamID count: **30**, Meters: **3**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `compon` | Comp On | - | 0.0 | 1.0 | 1.0 | Toggle |
| 1 `levelref` | Level Ref | - | 0.0 | 1.0 | 0.0 | Choice |
| 2 `makeup` | Makeup | dB | -40.0 | 40.0 | 0.0 | Linear |
| 3 `threshold` | Threshold | dB | -100.0 | 0.0 | 0.0 | Linear |
| 4 `ratio` | Ratio | :1 | 0.5 | 50.0 | 3.0 | Log |
| 5 `cancel` | Cancel | - | 0.0 | 1.0 | 0.0 | Toggle |
| 6 `attack` | Attack | ms | 0.01 | 1000.0 | 5.0 | Log |
| 7 `release` | Release | ms | 1.0 | 10000.0 | 120.0 | Log |
| 8 `pdr` | Smart Rel | ms | 0.0 | 1000.0 | 0.0 | Linear |
| 9 `compeq` | Comp EQ | - | 0.0 | 2.0 | 0.0 | Choice |
| 10 `gateon` | Gate On | - | 0.0 | 1.0 | 0.0 | Toggle |
| 11 `gatemode` | Gate Mode | - | 0.0 | 1.0 | 0.0 | Choice |
| 12 `floor` | Floor | dB | -80.0 | 12.0 | -80.0 | Linear |
| 13 `expslope` | Expander Slope | :1 | 2.0 | 10.0 | 2.0 | Linear |
| 14 `gateopen` | Gate Open | dB | -100.0 | 0.0 | -60.0 | Linear |
| 15 `gateclose` | Gate Close | dB | -100.0 | 0.0 | -64.0 | Linear |
| 16 `gateattack` | Gate Attack | ms | 0.01 | 1000.0 | 0.5 | Log |
| 17 `gaterelease` | Gate Release | ms | 1.0 | 10000.0 | 150.0 | Log |
| 18 `gatehold` | Gate Hold | ms | 0.01 | 5000.0 | 20.0 | Log |
| 19 `gateeq` | Gate EQ | - | 0.0 | 2.0 | 0.0 | Choice |
| 20 `link` | Link | - | 0.0 | 1.0 | 0.0 | Toggle |
| 21 `filtertype` | Filter | - | 0.0 | 3.0 | 2.0 | Choice |
| 22 `filterfreq` | Filter Freq | Hz | 16.0 | 21000.0 | 200.0 | Log |
| 23 `filterq` | Filter Q | - | 0.1 | 0.6 | 0.5 | Linear |
| 24 `lookahead` | Lookahead | - | 0.0 | 1.0 | 1.0 | Toggle |
| 25 `key` | Key | - | 0.0 | 2.0 | 0.0 | Choice |
| 26 `monitor` | Monitor | - | 0.0 | 2.0 | 0.0 | Choice |
| 27 `inputl` | Input Left | dB | -24.0 | 0.0 | 0.0 | Linear |
| 28 `inputr` | Input Right | dB | -24.0 | 0.0 | 0.0 | Linear |
| 29 `output` | Output | dB | -40.0 | 18.0 | 0.0 | Linear |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| COMP | dB | -40.0 | 0.0 |
| GATE | dB | -80.0 | 0.0 |
| INPUT | dB | -60.0 | 0.0 |

**Producer sweet-spot starting numbers**

| Context | Comp On | Level Ref | Makeup | Threshold |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 1.0 | 0.0 | 0.0 dB | -18 dB |
| 808/Bass | 1.0 | 0.0 | 0.0 dB | -14 dB |
| Acoustic | 1.0 | 0.0 | 0.0 dB | -22 dB |
| Master | 1.0 | 0.0 | 0.0 dB | -9 dB |

### Territory

- ParamID count: **13**, Meters: **2**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `x1` | Crossover 1 | Hz | 40.0 | 350.0 | 100.0 | Log |
| 1 `x2` | Crossover 2 | Hz | 150.0 | 3000.0 | 600.0 | Log |
| 2 `x3` | Crossover 3 | Hz | 1000.0 | 16000.0 | 5000.0 | Log |
| 3 `q` | Crossover Q | - | 0.1 | 0.75 | 0.6 | Linear |
| 4 `releasemode` | Release Mode | - | 0.0 | 1.0 | 0.0 | Choice |
| 5 `behavior` | Let-Go | - | 0.0 | 1.0 | 0.0 | Choice |
| 6 `knee` | Knee | - | 0.0 | 100.0 | 50.0 | Linear |
| 7 `output` | Output | dB | -18.0 | 18.0 | 0.0 | Linear |
| 8 `x4` | Crossover 4 | Hz | 4000.0 | 16000.0 | 11071.0 | Log |
| 9 `makeup` | Makeup | - | 0.0 | 1.0 | 0.0 | Choice |
| 10 `adaptive` | Adaptive | dB | -40.0 | 12.0 | -40.0 | Linear |
| 11 `trim` | Trim | - | 0.0 | 1.0 | 0.0 | Toggle |
| 12 `dither` | Dither | - | 0.0 | 1.0 | 1.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| OUTPUT | dBFS | -60.0 | 3.0 |
| OUTPUT | dBFS | -60.0 | 3.0 |

**Producer sweet-spot starting numbers**

| Context | Crossover 1 | Crossover 2 | Crossover 3 | Crossover Q |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 100.0 Hz | 600.0 Hz | 5000.0 Hz | 0.6 |
| 808/Bass | 100.0 Hz | 600.0 Hz | 5000.0 Hz | 0.6 |
| Acoustic | 100.0 Hz | 600.0 Hz | 5000.0 Hz | 0.6 |
| Master | 100.0 Hz | 600.0 Hz | 5000.0 Hz | 0.6 |

### TheDon

- ParamID count: **7**, Meters: **2**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `threshold` | Threshold | - | 0.0 | 20.0 | 20.0 | Choice |
| 1 `ratio` | Ratio | - | 0.0 | 4.0 | 0.0 | Choice |
| 2 `decay` | Decay | - | 0.0 | 5.0 | 2.0 | Choice |
| 3 `output` | Output | dB | -18.0 | 18.0 | 0.0 | Linear |
| 4 `meter` | Meter | - | 0.0 | 2.0 | 1.0 | Choice |
| 5 `analog` | Hum | - | 0.0 | 2.0 | 0.0 | Choice |
| 6 `vucal` | VU Zero | dB | 8.0 | 24.0 | 18.0 | Linear |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| INPUT | VU | -20.0 | 3.0 |
| OUTPUT | VU | -20.0 | 3.0 |

**Producer sweet-spot starting numbers**

| Context | Threshold | Ratio | Decay | Output |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 20.0 | 0.0 | 2.0 | 0.0 dB |
| 808/Bass | 20.0 | 0.0 | 2.0 | 0.0 dB |
| Acoustic | 20.0 | 0.0 | 2.0 | 0.0 dB |
| Master | 20.0 | 0.0 | 2.0 | -0.3 dB |

### TommyGun

- ParamID count: **5**, Meters: **0**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `amount` | Amount | /10 | 0.0 | 10.0 | 0.0 | Linear |
| 1 `rate` | Rate | - | 0.0 | 4.0 | 2.0 | Choice |
| 2 `offset` | Offset | deg | -180.0 | 180.0 | 0.0 | Linear |
| 3 `syncsource` | Tempo From | - | 0.0 | 1.0 | 0.0 | Choice |
| 4 `bpm` | BPM | - | 60.0 | 200.0 | 120.0 | Linear |

**Producer sweet-spot starting numbers**

| Context | Amount | Rate | Offset | Tempo From |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 /10 | 2.0 | 0.0 deg | 0.0 |
| 808/Bass | 0.0 /10 | 2.0 | 0.0 deg | 0.0 |
| Acoustic | 0.0 /10 | 2.0 | 0.0 deg | 0.0 |
| Master | 0.0 /10 | 2.0 | 0.0 deg | 0.0 |

### Transients

- ParamID count: **8**, Meters: **2**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `range` | Range | dB | -24.0 | 18.0 | 0.0 | Linear |
| 1 `sens` | Pickup | - | -10.0 | 10.0 | 0.0 | Linear |
| 2 `duration` | Length | ms | 0.01 | 500.0 | 4.1 | Log |
| 3 `release` | Release | ms | 0.5 | 500.0 | 10.0 | Log |
| 4 `output` | Output | dB | -18.0 | 18.0 | 0.0 | Linear |
| 5 `trim` | Trim | - | 0.0 | 1.0 | 0.0 | Toggle |
| 6 `mrange` | Master Range | dB | -24.0 | 24.0 | 0.0 | Linear |
| 7 `msens` | Master Pickup | - | -10.0 | 10.0 | 0.0 | Linear |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| OUTPUT | dBFS | -60.0 | 3.0 |
| OUTPUT | dBFS | -60.0 | 3.0 |

**Producer sweet-spot starting numbers**

| Context | Range | Pickup | Length | Release |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 dB | 0.0 | 4.1 ms | 120 ms |
| 808/Bass | 0.0 dB | 0.0 | 4.1 ms | 180 ms |
| Acoustic | 0.0 dB | 0.0 | 4.1 ms | 150 ms |
| Master | 0.0 dB | 0.0 | 4.1 ms | 250 ms |

## Hideout - Spatial / Reverb / Delay

### BackAlley

- ParamID count: **15**, Meters: **0**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `echoon` | Echo | - | 0.0 | 1.0 | 1.0 | Toggle |
| 1 `sync` | Sync | - | 0.0 | 2.0 | 2.0 | Choice |
| 2 `bpm` | BPM | - | 40.0 | 300.0 | 120.0 | Linear |
| 3 `time` | Time | ms | 1.0 | 3500.0 | 300.0 | Log |
| 4 `feedback` | Feedback | % | 0.0 | 100.0 | 35.0 | Linear |
| 5 `pingpong` | Ping Pong | - | 0.0 | 1.0 | 0.0 | Toggle |
| 6 `echolevel` | Echo Level | dB | -60.0 | 0.0 | -12.0 | Linear |
| 7 `reverbon` | Reverb | - | 0.0 | 1.0 | 1.0 | Toggle |
| 8 `length` | Reverb Length | s | 0.5 | 20.0 | 2.0 | Log |
| 9 `type` | Reverb Type | - | 0.0 | 1.0 | 0.0 | Choice |
| 10 `reverblevel` | Reverb Level | dB | -60.0 | 0.0 | -12.0 | Linear |
| 11 `highpass` | Hi-Pass | Hz | 30.0 | 1500.0 | 30.0 | Log |
| 12 `lowpass` | Lo-Pass | Hz | 1500.0 | 21000.0 | 21000.0 | Log |
| 13 `mono` | Mono | - | 0.0 | 10.0 | 10.0 | Linear |
| 14 `mix` | Mix | % | 0.0 | 100.0 | 0.0 | Linear |

**Producer sweet-spot starting numbers**

| Context | Echo | Sync | BPM | Time |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 1.0 | 2.0 | 120.0 | 300.0 ms |
| 808/Bass | 1.0 | 2.0 | 120.0 | 300.0 ms |
| Acoustic | 1.0 | 2.0 | 120.0 | 300.0 ms |
| Master | 1.0 | 2.0 | 120.0 | 300.0 ms |

### BigHouse

- ParamID count: **20**, Meters: **2**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `type` | Type | - | 0.0 | 11.0 | 0.0 | Choice |
| 1 `variation` | Variation | - | 0.0 | 6.0 | 0.0 | Choice |
| 2 `predelay` | Pre-Delay | ms | -160.0 | 160.0 | 0.0 | Linear |
| 3 `time` | Time | s | 0.1 | 20.0 | 2.5 | Log |
| 4 `size` | Size | % | 1.0 | 100.0 | 60.0 | Linear |
| 5 `diffusion` | Diffusion | % | 1.0 | 100.0 | 60.0 | Linear |
| 6 `decay` | Decay | - | 0.04 | 3.5 | 3.5 | Log |
| 7 `early` | Early | dB | -40.0 | 0.0 | -6.0 | Linear |
| 8 `reverb` | Reverb | dB | -40.0 | 0.0 | 0.0 | Linear |
| 9 `mix` | Mix | % | 0.0 | 100.0 | 0.0 | Linear |
| 10 `lowdamp` | Low Damp | Hz | 16.0 | 1600.0 | 200.0 | Log |
| 11 `lowratio` | Low Ratio | x | 0.1 | 2.0 | 1.0 | Linear |
| 12 `highdamp` | High Damp | Hz | 1000.0 | 21000.0 | 6000.0 | Log |
| 13 `highratio` | High Ratio | x | 0.1 | 2.0 | 0.6 | Linear |
| 14 `eqlow` | EQ Low | Hz | 16.0 | 1600.0 | 100.0 | Log |
| 15 `eqlowgain` | EQ Low Gain | dB | -24.0 | 12.0 | 0.0 | Linear |
| 16 `eqhigh` | EQ High | Hz | 1000.0 | 21000.0 | 8000.0 | Log |
| 17 `eqhighgain` | EQ High Gain | dB | -24.0 | 12.0 | 0.0 | Linear |
| 18 `gain` | Gain | dB | -24.0 | 0.0 | 0.0 | Linear |
| 19 `reset` | Reset Peaks | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| PEAK L | dBFS | -60.0 | 6.0 |
| PEAK R | dBFS | -60.0 | 6.0 |

**Producer sweet-spot starting numbers**

| Context | Type | Variation | Pre-Delay | Time |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 | 0.0 | 0.0 ms | 2.5 s |
| 808/Bass | 0.0 | 0.0 | 0.0 ms | 2.5 s |
| Acoustic | 0.0 | 0.0 | 0.0 ms | 2.5 s |
| Master | 0.0 | 0.0 | 0.0 ms | 2.5 s |

### BodyDouble

- ParamID count: **16**, Meters: **2**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `directon` | Direct | - | 0.0 | 1.0 | 1.0 | Toggle |
| 1 `directgain` | Direct Gain | dB | -48.0 | 0.0 | 0.0 | Linear |
| 2 `directpan` | Direct Pan | deg | -45.0 | 45.0 | 0.0 | Linear |
| 3 `aligndirect` | Dry In Time | - | 0.0 | 1.0 | 0.0 | Toggle |
| 4 `fbhighpass` | Feedback Hi-Pass | Hz | 16.0 | 21357.0 | 16.0 | Log |
| 5 `range` | Lowest Note | - | 0.0 | 1.0 | 1.0 | Choice |
| 6 `modreset` | Mod Reset | - | 0.0 | 1.0 | 0.0 | Toggle |
| 7 `routing` | Feed | - | 0.0 | 1.0 | 0.0 | Choice |
| 8 `lowon` | Low Shelf | - | 0.0 | 1.0 | 1.0 | Toggle |
| 9 `lowgain` | Low Shelf Gain | dB | -88.0 | 12.0 | 0.0 | Linear |
| 10 `lowfreq` | Low Shelf Freq | Hz | 16.0 | 21357.0 | 101.0 | Log |
| 11 `highon` | High Shelf | - | 0.0 | 1.0 | 1.0 | Toggle |
| 12 `highgain` | High Shelf Gain | dB | -88.0 | 12.0 | 0.0 | Linear |
| 13 `highfreq` | High Shelf Freq | Hz | 16.0 | 21357.0 | 1306.0 | Log |
| 14 `output` | Output | dB | -24.0 | 0.0 | 0.0 | Linear |
| 15 `reset` | Reset Peaks | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| PEAK L | dBFS | -60.0 | 6.0 |
| PEAK R | dBFS | -60.0 | 6.0 |

**Producer sweet-spot starting numbers**

| Context | Direct | Direct Gain | Direct Pan | Dry In Time |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 1.0 | 0.0 dB | 0.0 deg | 0.0 |
| 808/Bass | 1.0 | 0.0 dB | 0.0 deg | 0.0 |
| Acoustic | 1.0 | 0.0 dB | 0.0 deg | 0.0 |
| Master | 1.0 | 0.0 dB | 0.0 deg | 0.0 |

### Coil

- ParamID count: **10**, Meters: **0**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `drive` | Drive | - | 0.0 | 100.0 | 0.0 | Linear |
| 1 `predelay` | Pre-Delay | ms | 0.0 | 600.0 | 0.0 | Linear |
| 2 `headroom` | Headroom | - | 0.0 | 100.0 | 30.0 | Linear |
| 3 `tank` | Tank | - | 0.0 | 6.0 | 3.0 | Choice |
| 4 `length` | Length | - | 0.0 | 2.0 | 1.0 | Choice |
| 5 `treble` | Treble | dB | -18.0 | 18.0 | 0.0 | Linear |
| 6 `bass` | Bass | dB | -18.0 | 18.0 | 0.0 | Linear |
| 7 `mix` | Mix | % | 0.0 | 100.0 | 0.0 | Linear |
| 8 `output` | Output | dB | -18.0 | 18.0 | 0.0 | Linear |
| 9 `width` | Width | - | 0.0 | 1.0 | 0.0 | Toggle |

**Producer sweet-spot starting numbers**

| Context | Drive | Pre-Delay | Headroom | Tank |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 | 0.0 ms | 30.0 | 3.0 |
| 808/Bass | 0.0 | 0.0 ms | 30.0 | 3.0 |
| Acoustic | 0.0 | 0.0 ms | 30.0 | 3.0 |
| Master | 0.0 | 0.0 ms | 30.0 | 3.0 |

### ColdCase

- ParamID count: **32**, Meters: **2**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `notches` | Notch Pairs | - | 0.0 | 5.0 | 2.0 | Choice |
| 1 `half` | Half Pair | - | 0.0 | 1.0 | 0.0 | Toggle |
| 2 `depth` | Depth | - | 0.0 | 100.0 | 0.0 | Linear |
| 3 `notchflip` | Notch Flip | - | 0.0 | 1.0 | 0.0 | Toggle |
| 4 `stereo` | Stereo | - | 0.0 | 100.0 | 0.0 | Linear |
| 5 `lowcuton` | Low Cut | - | 0.0 | 1.0 | 0.0 | Toggle |
| 6 `lowcut` | Low Cut Freq | Hz | 20.0 | 1000.0 | 80.0 | Log |
| 7 `run` | Run | - | 0.0 | 1.0 | 1.0 | Toggle |
| 8 `wave` | Wave | - | 0.0 | 4.0 | 3.0 | Choice |
| 9 `rate` | Rate | /beat | 0.01 | 16.0 | 0.25 | Log |
| 10 `multiplier` | Multiplier | - | 0.0 | 6.0 | 2.0 | Choice |
| 11 `tempo` | Tempo | - | 0.0 | 1.0 | 0.0 | Choice |
| 12 `bpm` | BPM | - | 20.0 | 300.0 | 120.0 | Linear |
| 13 `low` | Low | Hz | 20.0 | 20000.0 | 200.0 | Log |
| 14 `high` | High | Hz | 20.0 | 20000.0 | 2000.0 | Log |
| 15 `loop` | Loop | - | 0.0 | 1.0 | 1.0 | Toggle |
| 16 `decay` | Decay | - | 0.0 | 100.0 | 40.0 | Linear |
| 17 `loopflip` | Loop Flip | - | 0.0 | 1.0 | 0.0 | Toggle |
| 18 `delay` | Delay | ms | 0.1 | 100.0 | 5.0 | Log |
| 19 `density` | Density | - | 0.0 | 100.0 | 30.0 | Linear |
| 20 `hitame` | Hi Tame | - | 0.0 | 1.0 | 0.3 | Linear |
| 21 `loopfilter` | Loop Filter | - | 0.0 | 2.0 | 0.0 | Choice |
| 22 `loopfreq` | Loop Freq | Hz | 20.0 | 20000.0 | 2000.0 | Log |
| 23 `width` | Width | % | 0.0 | 200.0 | 100.0 | Linear |
| 24 `rotate` | Rotate | deg | -45.0 | 45.0 | 0.0 | Linear |
| 25 `highcuton` | High Cut | - | 0.0 | 1.0 | 0.0 | Toggle |
| 26 `highcut` | High Cut Freq | Hz | 1000.0 | 20000.0 | 12000.0 | Log |
| 27 `predelay` | Pre-Delay | ms | 0.0 | 100.0 | 0.0 | Linear |
| 28 `wetmode` | Wet Mode | - | 0.0 | 2.0 | 0.0 | Choice |
| 29 `mix` | Mix | % | 0.0 | 100.0 | 0.0 | Linear |
| 30 `gain` | Gain | dB | -18.0 | 18.0 | 0.0 | Linear |
| 31 `reset` | Reset Peaks | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| PEAK L | dBFS | -60.0 | 6.0 |
| PEAK R | dBFS | -60.0 | 6.0 |

**Producer sweet-spot starting numbers**

| Context | Notch Pairs | Half Pair | Depth | Notch Flip |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 2.0 | 0.0 | 0.0 | 0.0 |
| 808/Bass | 2.0 | 0.0 | 0.0 | 0.0 |
| Acoustic | 2.0 | 0.0 | 0.0 | 0.0 |
| Master | 2.0 | 0.0 | 0.0 | 0.0 |

### DeadDrop

- ParamID count: **20**, Meters: **1**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `sync` | Sync | - | 0.0 | 2.0 | 0.0 | Choice |
| 1 `bpm` | BPM | - | 40.0 | 300.0 | 120.0 | Linear |
| 2 `time` | Time | ms | 1.0 | 3500.0 | 375.0 | Log |
| 3 `tap` | Tap | - | 0.0 | 1.0 | 0.0 | Toggle |
| 4 `dual` | Split Times | - | 0.0 | 1.0 | 0.0 | Toggle |
| 5 `timer` | Time R | ms | 1.0 | 3500.0 | 500.0 | Log |
| 6 `feedback` | Feedback | % | 0.0 | 200.0 | 60.0 | Linear |
| 7 `pingpong` | Ping Pong | - | 0.0 | 1.0 | 0.0 | Toggle |
| 8 `pingstart` | Ping Pong Start | - | 0.0 | 1.0 | 0.0 | Choice |
| 9 `phasel` | Phase L | - | 0.0 | 1.0 | 0.0 | Toggle |
| 10 `phaser` | Phase R | - | 0.0 | 1.0 | 0.0 | Toggle |
| 11 `highpass` | Hi-Pass | Hz | 19.0 | 20000.0 | 19.0 | Log |
| 12 `lowpass` | Lo-Pass | Hz | 20.0 | 21000.0 | 21000.0 | Log |
| 13 `link` | Tie Filters | Hz | 20.0 | 20000.0 | 632.0 | Log |
| 14 `moddepth` | Mod Depth | - | 0.0 | 100.0 | 0.0 | Linear |
| 15 `modrate` | Mod Rate | Hz | 0.1 | 6000.0 | 0.1 | Log |
| 16 `analog` | Vintage | - | 0.0 | 4.0 | 2.0 | Choice |
| 17 `lofi` | Lo-Res | - | 0.0 | 1.0 | 0.0 | Toggle |
| 18 `mix` | Mix | % | 0.0 | 100.0 | 0.0 | Linear |
| 19 `output` | Output | dB | -18.0 | 18.0 | 0.0 | Linear |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| OUTPUT | dBFS | -48.0 | 0.0 |

**Producer sweet-spot starting numbers**

| Context | Sync | BPM | Time | Tap |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 | 120.0 | 375.0 ms | 0.0 |
| 808/Bass | 0.0 | 120.0 | 375.0 ms | 0.0 |
| Acoustic | 0.0 | 120.0 | 375.0 ms | 0.0 |
| Master | 0.0 | 120.0 | 375.0 ms | 0.0 |

### DriveBy

- ParamID count: **21**, Meters: **1**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `tracktime` | Pass Time | s | 0.5 | 30.0 | 4.0 | Log |
| 1 `centertime` | Closest At | % | 5.0 | 95.0 | 50.0 | Linear |
| 2 `start` | Start | % | -100.0 | 100.0 | -100.0 | Linear |
| 3 `end` | End | % | -100.0 | 100.0 | 100.0 | Linear |
| 4 `close` | Close | % | 0.0 | 100.0 | 70.0 | Linear |
| 5 `direction` | Direction | - | 0.0 | 1.0 | 0.0 | Choice |
| 6 `mode` | Mode | - | 0.0 | 1.0 | 0.0 | Choice |
| 7 `trigger` | Trigger | - | 0.0 | 1.0 | 0.0 | Choice |
| 8 `fire` | Fire | - | 0.0 | 1.0 | 0.0 | Toggle |
| 9 `gain` | Gain | % | 0.0 | 200.0 | 50.0 | Linear |
| 10 `gainon` | Gain On | - | 0.0 | 1.0 | 0.0 | Toggle |
| 11 `pan` | Pan | % | 0.0 | 200.0 | 100.0 | Linear |
| 12 `panon` | Pan On | - | 0.0 | 1.0 | 0.0 | Toggle |
| 13 `pitch` | Pitch | % | 0.0 | 200.0 | 100.0 | Linear |
| 14 `pitchon` | Pitch On | - | 0.0 | 1.0 | 0.0 | Toggle |
| 15 `air` | Air Loss | % | 0.0 | 200.0 | 100.0 | Linear |
| 16 `airon` | Air Loss On | - | 0.0 | 1.0 | 0.0 | Toggle |
| 17 `reverb` | Reverb | dB | -60.0 | 0.0 | -18.0 | Linear |
| 18 `reverbon` | Reverb On | - | 0.0 | 1.0 | 0.0 | Toggle |
| 19 `reverbtime` | Reverb Length | s | 0.2 | 10.0 | 2.0 | Log |
| 20 `brightness` | Reverb Tone | - | 0.0 | 1.0 | 0.5 | Linear |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| PROGRESS | s | 0.0 | 30.0 |

**Producer sweet-spot starting numbers**

| Context | Pass Time | Closest At | Start | End |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 4.0 s | 50.0 % | -100.0 % | 100.0 % |
| 808/Bass | 4.0 s | 50.0 % | -100.0 % | 100.0 % |
| Acoustic | 4.0 s | 50.0 % | -100.0 % | 100.0 % |
| Master | 4.0 s | 50.0 % | -100.0 % | 100.0 % |

### Fingerprint

- ParamID count: **10**, Meters: **2**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `start` | Start | s | 0.0 | 1.0 | 0.0 | Linear |
| 1 `length` | Length | s | 0.0 | 6.0 | 6.0 | Linear |
| 2 `decay` | Decay | x | 0.25 | 1.0 | 1.0 | Linear |
| 3 `mix` | Mix | % | 0.0 | 100.0 | 0.0 | Linear |
| 4 `direct` | Direct | - | 0.0 | 1.0 | 0.0 | Toggle |
| 5 `predelay` | Pre-Delay | ms | 0.0 | 500.0 | 0.0 | Linear |
| 6 `drydelay` | Dry Delay | ms | 0.0 | 30.0 | 0.0 | Linear |
| 7 `cpu` | CPU | - | 0.0 | 1.0 | 0.0 | Choice |
| 8 `output` | Output | dB | -50.0 | 0.0 | 0.0 | Linear |
| 9 `crosstalk` | Crosstalk | % | 0.0 | 100.0 | 0.0 | Linear |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| RT60 | s | 0.0 | 8.0 |
| READY | - | 0.0 | 1.0 |

**Producer sweet-spot starting numbers**

| Context | Start | Length | Decay | Mix |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 s | 6.0 s | 1.0 x | 0.0 % |
| 808/Bass | 0.0 s | 6.0 s | 1.0 x | 0.0 % |
| Acoustic | 0.0 s | 6.0 s | 1.0 x | 0.0 % |
| Master | 0.0 s | 6.0 s | 1.0 x | 0.0 % |

### Fixer

- ParamID count: **2**, Meters: **3**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `input` | Input | dB | -18.0 | 18.0 | 0.0 | Linear |
| 1 `output` | Output | dB | -18.0 | 18.0 | 0.0 | Linear |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| MUD | dB | -12.0 | 0.0 |
| HARSH | dB | -12.0 | 0.0 |
| FIZZ | dB | -12.0 | 0.0 |

**Producer sweet-spot starting numbers**

| Context | Input | Output |
|:--------|:-----|:-----|
| Vocals | 0.0 dB | 0.0 dB |
| 808/Bass | 0.0 dB | 0.0 dB |
| Acoustic | 0.0 dB | 0.0 dB |
| Master | 0.0 dB | -0.3 dB |

### GrandLarceny

- ParamID count: **36**, Meters: **3**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `velcurve` | Velocity Curve | - | -50.0 | 50.0 | 0.0 | Linear |
| 1 `formant` | Formant | st | -12.0 | 12.0 | 0.0 | Linear |
| 2 `tune` | Tune | cents | -100.0 | 100.0 | 0.0 | Linear |
| 3 `main` | Main | % | 0.0 | 100.0 | 100.0 | Linear |
| 4 `keyup` | Key Up | % | 0.0 | 100.0 | 25.0 | Linear |
| 5 `mechanics` | Mechanics | % | 0.0 | 100.0 | 25.0 | Linear |
| 6 `pedalnoise` | Pedal Sound | % | 0.0 | 100.0 | 0.0 | Linear |
| 7 `squeeze` | Squeeze | % | 0.0 | 100.0 | 50.0 | Linear |
| 8 `sympathy` | Sympathy | % | 0.0 | 100.0 | 35.0 | Linear |
| 9 `bass` | Bass | - | -50.0 | 50.0 | 0.0 | Linear |
| 10 `mid` | Mid | - | -50.0 | 50.0 | 0.0 | Linear |
| 11 `treble` | Treble | - | -50.0 | 50.0 | 0.0 | Linear |
| 12 `volume` | Volume | - | 0.0 | 10.0 | 7.0 | Linear |
| 13 `limit` | Limit | - | 0.0 | 1.0 | 0.0 | Toggle |
| 14 `fxon` | Effects | - | 0.0 | 1.0 | 1.0 | Toggle |
| 15 `tremon` | Tremolo | - | 0.0 | 1.0 | 1.0 | Toggle |
| 16 `tremsync` | Tremolo Sync | - | 0.0 | 1.0 | 1.0 | Choice |
| 17 `tremhz` | Tremolo Rate | Hz | 0.25 | 28.0 | 4.0 | Log |
| 18 `tremdepth` | Tremolo Depth | - | 0.0 | 100.0 | 0.0 | Linear |
| 19 `panon` | Auto Pan | - | 0.0 | 1.0 | 1.0 | Toggle |
| 20 `pansync` | Auto Pan Sync | - | 0.0 | 1.0 | 1.0 | Choice |
| 21 `panhz` | Auto Pan Rate | Hz | 0.25 | 28.0 | 1.0 | Log |
| 22 `pandepth` | Auto Pan Depth | - | 0.0 | 100.0 | 0.0 | Linear |
| 23 `phon` | Phaser | - | 0.0 | 1.0 | 1.0 | Toggle |
| 24 `phmix` | Phaser Mix | % | 0.0 | 100.0 | 0.0 | Linear |
| 25 `phsync` | Phaser Sync | - | 0.0 | 1.0 | 0.0 | Choice |
| 26 `phhz` | Phaser Rate | Hz | 0.01 | 22.0 | 0.03 | Log |
| 27 `phdepth` | Phaser Depth | - | 0.0 | 100.0 | 0.0 | Linear |
| 28 `chon` | Chorus | - | 0.0 | 1.0 | 0.0 | Toggle |
| 29 `chdepth` | Chorus Depth | - | 0.0 | 100.0 | 0.0 | Linear |
| 30 `rvmix` | Reverb Mix | % | 0.0 | 100.0 | 0.0 | Linear |
| 31 `rvpre` | Reverb Pre-Delay | ms | 20.0 | 180.0 | 55.0 | Linear |
| 32 `rvtime` | Reverb Time | s | 0.4 | 6.0 | 2.0 | Log |
| 33 `rvdamp` | Reverb Damp | - | 0.1 | 2.0 | 0.8 | Linear |
| 34 `pedal` | Sustain Pedal | - | 0.0 | 1.0 | 0.0 | Toggle |
| 35 `latch` | Latch Keys | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| OUT L | dBFS | -60.0 | 0.0 |
| OUT R | dBFS | -60.0 | 0.0 |
| VOICES | - | 0.0 | 32.0 |

**Producer sweet-spot starting numbers**

| Context | Velocity Curve | Formant | Tune | Main |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 | 0.0 st | 0.0 cents | 100.0 % |
| 808/Bass | 0.0 | 0.0 st | 0.0 cents | 100.0 % |
| Acoustic | 0.0 | 0.0 st | 0.0 cents | 100.0 % |
| Master | 0.0 | 0.0 st | 0.0 cents | 100.0 % |

### Hustle

- ParamID count: **15**, Meters: **0**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `sync` | Sync | - | 0.0 | 1.0 | 1.0 | Choice |
| 1 `rate` | Rate | Hz | 0.01 | 60.0 | 0.2 | Log |
| 2 `factor` | Multiplier | - | 0.0 | 9.0 | 2.0 | Choice |
| 3 `wave` | Wave | - | 0.0 | 4.0 | 4.0 | Choice |
| 4 `amdepth` | Level Depth | % | 0.0 | 100.0 | 0.0 | Linear |
| 5 `amon` | Level | - | 0.0 | 1.0 | 1.0 | Toggle |
| 6 `amphase` | Level Phase | - | 0.0 | 3.0 | 0.0 | Choice |
| 7 `fmdepth` | Pitch Depth | % | 0.0 | 100.0 | 0.0 | Linear |
| 8 `fmon` | Pitch | - | 0.0 | 1.0 | 1.0 | Toggle |
| 9 `fmphase` | Pitch Phase | - | 0.0 | 3.0 | 0.0 | Choice |
| 10 `rotcenter` | Swing Center | deg | -180.0 | 180.0 | 0.0 | Linear |
| 11 `roton` | Swing | - | 0.0 | 1.0 | 1.0 | Toggle |
| 12 `rotrange` | Swing Range | deg | 1.0 | 360.0 | 90.0 | Linear |
| 13 `gain` | Gain | dB | -12.0 | 12.0 | 0.0 | Linear |
| 14 `mix` | Mix | % | 0.0 | 100.0 | 0.0 | Linear |

**Producer sweet-spot starting numbers**

| Context | Sync | Rate | Multiplier | Wave |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 1.0 | 0.2 Hz | 2.0 | 4.0 |
| 808/Bass | 1.0 | 0.2 Hz | 2.0 | 4.0 |
| Acoustic | 1.0 | 0.2 Hz | 2.0 | 4.0 |
| Master | 1.0 | 0.2 Hz | 2.0 | 4.0 |

### Informant

- ParamID count: **24**, Meters: **2**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `modulator` | Modulator | - | 0.0 | 2.0 | 0.0 | Choice |
| 1 `carrier` | Carrier | - | 0.0 | 3.0 | 0.0 | Choice |
| 2 `noisefilter` | Noise Filter | - | 0.0 | 2.0 | 0.0 | Choice |
| 3 `noisefreq` | Noise Freq | Hz | 16.0 | 16000.0 | 250.0 | Log |
| 4 `sound` | Sound | - | 0.0 | 9.0 | 0.0 | Choice |
| 5 `tune` | Tune | Hz | 220.0 | 880.0 | 440.0 | Linear |
| 6 `spread` | Spread | - | 0.0 | 1.0 | 0.0 | Linear |
| 7 `pressure` | Squeeze | dB | 0.0 | 50.0 | 20.0 | Linear |
| 8 `formant` | Formant | x | 0.5 | 2.0 | 1.0 | Log |
| 9 `smoothing` | Lag | - | 60.0 | 800.0 | 60.0 | Log |
| 10 `release` | Hold | ms | 50.0 | 5000.0 | 100.0 | Log |
| 11 `carrierlevel` | Carrier Level | dB | -60.0 | 0.0 | -60.0 | Linear |
| 12 `modulatorlevel` | Modulator Level | dB | -60.0 | 0.0 | 0.0 | Linear |
| 13 `noiselevel` | Noise Level | dB | -60.0 | 0.0 | -60.0 | Linear |
| 14 `morphlevel` | Vocoded Level | dB | -60.0 | 6.0 | -60.0 | Linear |
| 15 `carriersolo` | Carrier Solo | - | 0.0 | 1.0 | 0.0 | Toggle |
| 16 `modulatorsolo` | Modulator Solo | - | 0.0 | 1.0 | 0.0 | Toggle |
| 17 `noisesolo` | Noise Solo | - | 0.0 | 1.0 | 0.0 | Toggle |
| 18 `morphsolo` | Vocoded Solo | - | 0.0 | 1.0 | 0.0 | Toggle |
| 19 `carriermute` | Carrier Mute | - | 0.0 | 1.0 | 0.0 | Toggle |
| 20 `modulatormute` | Modulator Mute | - | 0.0 | 1.0 | 0.0 | Toggle |
| 21 `noisemute` | Noise Mute | - | 0.0 | 1.0 | 0.0 | Toggle |
| 22 `morphmute` | Vocoded Mute | - | 0.0 | 1.0 | 0.0 | Toggle |
| 23 `sustain` | Latch | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| OUT L | dBFS | -60.0 | 3.0 |
| OUT R | dBFS | -60.0 | 3.0 |

**Producer sweet-spot starting numbers**

| Context | Modulator | Carrier | Noise Filter | Noise Freq |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 | 0.0 | 0.0 | 120 Hz / 3 kHz / 10 kHz |
| 808/Bass | 0.0 | 0.0 | 0.0 | 40 Hz / 80 Hz / 2 kHz |
| Acoustic | 0.0 | 0.0 | 0.0 | 80 Hz / 1.2 kHz / 8 kHz |
| Master | 0.0 | 0.0 | 0.0 | 60 Hz / 300 Hz / 8 kHz |

### PawnShop

- ParamID count: **36**, Meters: **2**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `deviceon` | Device | - | 0.0 | 1.0 | 1.0 | Toggle |
| 1 `device` | Sound | - | 0.0 | 3.0 | 1.0 | Choice |
| 2 `tone` | Tone | - | 0.0 | 100.0 | 50.0 | Linear |
| 3 `squash` | Squash | - | -10.0 | 10.0 | 0.0 | Linear |
| 4 `ringer` | Ringer | - | 0.0 | 100.0 | 0.0 | Linear |
| 5 `styler` | Decade | - | 0.0 | 3.0 | 1.0 | Choice |
| 6 `devicemix` | Device Mix | % | 0.0 | 100.0 | 0.0 | Linear |
| 7 `spaceon` | Space | - | 0.0 | 1.0 | 0.0 | Toggle |
| 8 `sync` | Sync | - | 0.0 | 2.0 | 2.0 | Choice |
| 9 `time` | Time | ms | 1.0 | 3500.0 | 250.0 | Log |
| 10 `note` | Note | - | 0.0 | 11.0 | 6.0 | Choice |
| 11 `bpm` | BPM | - | 40.0 | 240.0 | 120.0 | Linear |
| 12 `echolevel` | Echo | - | 0.0 | 100.0 | 50.0 | Linear |
| 13 `pingpong` | Ping Pong | - | 0.0 | 1.0 | 0.0 | Toggle |
| 14 `feedback` | Feedback | - | 0.0 | 100.0 | 30.0 | Linear |
| 15 `reverblevel` | Reverb Level | - | 0.0 | 100.0 | 40.0 | Linear |
| 16 `reverblength` | Reverb Length | - | 0.0 | 100.0 | 40.0 | Linear |
| 17 `reverbtype` | Reverb | - | 0.0 | 1.0 | 0.0 | Choice |
| 18 `spacemix` | Space Mix | % | 0.0 | 100.0 | 0.0 | Linear |
| 19 `noiseon` | Noise | - | 0.0 | 1.0 | 0.0 | Toggle |
| 20 `noisemode` | Noise Follows | - | 0.0 | 1.0 | 0.0 | Choice |
| 21 `threshold` | Threshold | dBFS | -60.0 | 0.0 | -30.0 | Linear |
| 22 `noiseplace` | Place | - | 0.0 | 1.0 | 1.0 | Choice |
| 23 `noiselevel` | Noise Level | dB | -60.0 | 0.0 | -30.0 | Linear |
| 24 `mechon` | Mechanics | - | 0.0 | 1.0 | 0.0 | Toggle |
| 25 `wowa` | Wow A | - | 0.0 | 100.0 | 0.0 | Linear |
| 26 `wobblea` | Wobble A | - | 0.0 | 100.0 | 0.0 | Linear |
| 27 `speeda` | Speed A | - | 0.0 | 100.0 | 30.0 | Linear |
| 28 `wowb` | Wow B | - | 0.0 | 100.0 | 0.0 | Linear |
| 29 `wobbleb` | Wobble B | - | 0.0 | 100.0 | 0.0 | Linear |
| 30 `speedb` | Speed B | - | 0.0 | 100.0 | 30.0 | Linear |
| 31 `input` | Input | dB | -18.0 | 18.0 | 0.0 | Linear |
| 32 `output` | Output | dB | -18.0 | 18.0 | 0.0 | Linear |
| 33 `lowcut` | Low Cut | Hz | 30.0 | 1500.0 | 30.0 | Log |
| 34 `highcut` | High Cut | Hz | 15000.0 | 21000.0 | 21000.0 | Linear |
| 35 `mono` | Mono | - | 0.0 | 10.0 | 10.0 | Linear |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| IN | dBFS | -60.0 | 6.0 |
| OUT | dBFS | -60.0 | 6.0 |

**Producer sweet-spot starting numbers**

| Context | Device | Sound | Tone | Squash |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 1.0 | 1.0 | 50.0 | 0.0 |
| 808/Bass | 1.0 | 1.0 | 50.0 | 0.0 |
| Acoustic | 1.0 | 1.0 | 50.0 | 0.0 |
| Master | 1.0 | 1.0 | 50.0 | 0.0 |

### SafeHouse

- ParamID count: **8**, Meters: **0**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `amount` | Room | % | 0.0 | 100.0 | 0.0 | Linear |
| 1 `front` | Speaker Angle | deg | 0.0 | 180.0 | 60.0 | Linear |
| 2 `rotate` | Head Turn | deg | -180.0 | 180.0 | 0.0 | Linear |
| 3 `head` | Head Size | cm | 35.0 | 75.0 | 55.0 | Linear |
| 4 `arc` | Ear To Ear | cm | 15.0 | 40.0 | 25.0 | Linear |
| 5 `mutel` | Mute L | - | 0.0 | 1.0 | 0.0 | Toggle |
| 6 `muter` | Mute R | - | 0.0 | 1.0 | 0.0 | Toggle |
| 7 `output` | Output | dB | -24.0 | 12.0 | 0.0 | Linear |

**Producer sweet-spot starting numbers**

| Context | Room | Speaker Angle | Head Turn | Head Size |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 % | 60.0 deg | 0.0 deg | 55.0 cm |
| 808/Bass | 0.0 % | 60.0 deg | 0.0 deg | 55.0 cm |
| Acoustic | 0.0 % | 60.0 deg | 0.0 deg | 55.0 cm |
| Master | 0.0 % | 60.0 deg | 0.0 deg | 55.0 cm |

### SixShooter

- ParamID count: **23**, Meters: **2**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `directon` | Dry | - | 0.0 | 1.0 | 1.0 | Toggle |
| 1 `directgain` | Dry Gain | dB | -24.0 | 0.0 | 0.0 | Linear |
| 2 `directrotate` | Direct Place | deg | -45.0 | 45.0 | 0.0 | Linear |
| 3 `sync` | Tempo | - | 0.0 | 1.0 | 0.0 | Choice |
| 4 `bpm` | BPM | - | 40.0 | 1200.0 | 120.0 | Log |
| 5 `grid` | Grid | - | 0.0 | 5.0 | 0.0 | Choice |
| 6 `snap` | Lock | - | 0.0 | 1.0 | 0.0 | Toggle |
| 7 `tap` | Tap Tempo | - | 0.0 | 1.0 | 0.0 | Toggle |
| 8 `modon` | Wobble | - | 0.0 | 1.0 | 0.0 | Toggle |
| 9 `modsync` | Mod Sync | - | 0.0 | 1.0 | 1.0 | Choice |
| 10 `modrate` | Mod Rate | Hz | 0.0 | 20.0 | 1.0 | Linear |
| 11 `modnote` | Mod Note | - | 0.0 | 5.0 | 2.0 | Choice |
| 12 `moddepth` | Mod Depth | ms | 0.0 | 500.0 | 5.0 | Linear |
| 13 `fbon` | Feedback | - | 0.0 | 1.0 | 0.0 | Toggle |
| 14 `fbmode` | Feedback Mode | - | 0.0 | 1.0 | 0.0 | Choice |
| 15 `fbgain` | Feedback Gain | % | 0.0 | 100.0 | 30.0 | Linear |
| 16 `fbdelay` | Feedback Delay | ms | 1.0 | 6000.0 | 500.0 | Log |
| 17 `fbrotate` | Feedback Place | deg | -45.0 | 45.0 | 0.0 | Linear |
| 18 `fbfilter` | Feedback Filter | - | 0.0 | 2.0 | 0.0 | Choice |
| 19 `fbfreq` | Feedback Freq | Hz | 100.0 | 20000.0 | 6000.0 | Log |
| 20 `fbfiltergain` | Feedback Filter Gain | dB | -18.0 | 0.0 | -3.0 | Linear |
| 21 `output` | Output | dB | -12.0 | 12.0 | 0.0 | Linear |
| 22 `reset` | Reset Peaks | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| PEAK L | dBFS | -60.0 | 6.0 |
| PEAK R | dBFS | -60.0 | 6.0 |

**Producer sweet-spot starting numbers**

| Context | Dry | Dry Gain | Direct Place | Tempo |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 1.0 | 0.0 dB | 0.0 deg | 0.0 |
| 808/Bass | 1.0 | 0.0 dB | 0.0 deg | 0.0 |
| Acoustic | 1.0 | 0.0 dB | 0.0 deg | 0.0 |
| Master | 1.0 | 0.0 dB | 0.0 deg | 0.0 |

### Speakeasy

- ParamID count: **25**, Meters: **2**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `dimension` | Room Shape | - | 1.0 | 3.99 | 3.0 | Linear |
| 1 `roomsize` | Room Size | m3 | 50.0 | 20000.0 | 8000.0 | Log |
| 2 `distance` | Distance | m | 0.5 | 50.0 | 1.0 | Log |
| 3 `link` | Real Room | - | 0.0 | 1.0 | 1.0 | Toggle |
| 4 `balance` | Balance | dB | -18.0 | 18.0 | 0.0 | Linear |
| 5 `decay` | Decay | s | 0.1 | 20.0 | 2.0 | Log |
| 6 `predelay` | Pre-Delay | ms | 10.0 | 500.0 | 30.0 | Log |
| 7 `density` | Density | - | 0.0 | 1.0 | 0.85 | Linear |
| 8 `revshelf` | Tail Dull | dB | -24.0 | 0.0 | 0.0 | Linear |
| 9 `erabsorb` | Early Dull | dB | -24.0 | 0.0 | -4.0 | Linear |
| 10 `freq` | Dull Above | Hz | 1000.0 | 20000.0 | 6000.0 | Log |
| 11 `lfdamp` | Low Hz | Hz | 20.0 | 1000.0 | 300.0 | Log |
| 12 `lfratio` | Low X | x | 0.1 | 2.0 | 1.0 | Linear |
| 13 `hfratio` | High X | x | 0.1 | 2.0 | 0.5 | Linear |
| 14 `hfdamp` | High Hz | Hz | 1000.0 | 20000.0 | 7000.0 | Log |
| 15 `evar` | Early Take | - | 0.0 | 6.0 | 0.0 | Choice |
| 16 `rvar` | Tail Take | - | 0.0 | 1.0 | 0.0 | Toggle |
| 17 `input` | Input | dB | -60.0 | 0.0 | 0.0 | Linear |
| 18 `direct` | Direct | - | 0.0 | 1.0 | 1.0 | Toggle |
| 19 `directgain` | Direct Gain | dB | -24.0 | 6.0 | 0.0 | Linear |
| 20 `early` | Early | - | 0.0 | 1.0 | 0.0 | Toggle |
| 21 `earlygain` | Early Gain | dB | -24.0 | 6.0 | 0.0 | Linear |
| 22 `reverb` | Reverb | - | 0.0 | 1.0 | 0.0 | Toggle |
| 23 `reverbgain` | Reverb Gain | dB | -24.0 | 6.0 | 0.0 | Linear |
| 24 `reset` | Reset Peaks | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| PEAK L | dBFS | -60.0 | 6.0 |
| PEAK R | dBFS | -60.0 | 6.0 |

**Producer sweet-spot starting numbers**

| Context | Room Shape | Room Size | Distance | Real Room |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 3.0 | 8000.0 m3 | 1.0 m | 1.0 |
| 808/Bass | 3.0 | 8000.0 m3 | 1.0 m | 1.0 |
| Acoustic | 3.0 | 8000.0 m3 | 1.0 m | 1.0 |
| Master | 3.0 | 8000.0 m3 | 1.0 m | 1.0 |

### Strapped

- ParamID count: **6**, Meters: **2**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `mode` | Mode | - | 0.0 | 3.0 | 0.0 | Choice |
| 1 `reamp` | Re-Amp | - | 0.0 | 1.0 | 0.0 | Toggle |
| 2 `sensitivity` | Sensitivity | dB | -10.0 | 10.0 | 0.0 | Linear |
| 3 `balance` | Balance | dB | -6.0 | 6.0 | 0.0 | Linear |
| 4 `output` | Output | dB | -10.0 | 10.0 | 0.0 | Linear |
| 5 `compresscolor` | Compress Style | - | 0.0 | 3.0 | 0.0 | Choice |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| INPUT | dBFS | -26.0 | 0.0 |
| OUTPUT | dBFS | -26.0 | 0.0 |

**Producer sweet-spot starting numbers**

| Context | Mode | Re-Amp | Sensitivity | Balance |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 | 0.0 | 0.0 dB | 0.0 dB |
| 808/Bass | 0.0 | 0.0 | 0.0 dB | 0.0 dB |
| Acoustic | 0.0 | 0.0 | 0.0 dB | 0.0 dB |
| Master | 0.0 | 0.0 | 0.0 dB | 0.0 dB |

### Swerve

- ParamID count: **17**, Meters: **2**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `delay` | Delay | ms | 0.0 | 20.0 | 2.2 | Linear |
| 1 `depth` | Depth | % | 0.0 | 100.0 | 0.0 | Linear |
| 2 `rate` | Rate | - | 0.0 | 20.0 | 0.2 | Linear |
| 3 `sync` | Sync | - | 0.0 | 1.0 | 0.0 | Choice |
| 4 `wave` | Wave | - | 0.0 | 1.0 | 0.0 | Choice |
| 5 `tie` | Tie | - | 0.0 | 1.0 | 0.0 | Toggle |
| 6 `hold` | Hold | - | 0.0 | 1.0 | 0.0 | Toggle |
| 7 `stereo` | Stereo | deg | 0.0 | 180.0 | 0.0 | Linear |
| 8 `feedback` | Feedback | % | 0.0 | 100.0 | 30.0 | Linear |
| 9 `loopflip` | Loop Flip | - | 0.0 | 1.0 | 0.0 | Toggle |
| 10 `mix` | Mix | % | 0.0 | 100.0 | 0.0 | Linear |
| 11 `wetflip` | Wet Flip | - | 0.0 | 1.0 | 0.0 | Toggle |
| 12 `filter` | Filter | - | 0.0 | 2.0 | 0.0 | Choice |
| 13 `filterfreq` | Filter Freq | Hz | 20.0 | 20000.0 | 1000.0 | Log |
| 14 `tape` | Tape | - | 0.0 | 1.0 | 0.0 | Toggle |
| 15 `gain` | Gain | dB | -12.0 | 12.0 | 0.0 | Linear |
| 16 `reset` | Reset Peaks | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| PEAK L | dBFS | -60.0 | 6.0 |
| PEAK R | dBFS | -60.0 | 6.0 |

**Producer sweet-spot starting numbers**

| Context | Delay | Depth | Rate | Sync |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 2.2 ms | 0.0 % | 0.2 | 0.0 |
| 808/Bass | 2.2 ms | 0.0 % | 0.2 | 0.0 |
| Acoustic | 2.2 ms | 0.0 % | 0.2 | 0.0 |
| Master | 2.2 ms | 0.0 % | 0.2 | 0.0 |

### VoxKit

- ParamID count: **17**, Meters: **11**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `gate` | Gate | dB | -80.0 | 0.0 | -80.0 | Linear |
| 1 `press` | Press | dB | -36.0 | 0.0 | 0.0 | Linear |
| 2 `ceiling` | Ceiling | dB | -36.0 | 0.0 | 0.0 | Linear |
| 3 `reset` | Reset Peaks | - | 0.0 | 1.0 | 0.0 | Toggle |
| 4 `threshold` | Threshold | dBFS | -60.0 | 0.0 | 0.0 | Linear |
| 5 `attack` | Attack | ms | 0.0 | 50.0 | 5.0 | Linear |
| 6 `gain` | Gain | dB | -30.0 | 0.0 | 0.0 | Linear |
| 7 `input` | Input | dB | -60.0 | 0.0 | 0.0 | Linear |
| 8 `output` | Output | dB | -24.0 | 12.0 | 0.0 | Linear |
| 9 `compthreshold` | Comp Threshold | dBFS | -52.0 | 0.0 | 0.0 | Linear |
| 10 `ratio` | Ratio | :1 | 0.5 | 40.0 | 1.0 | Log |
| 11 `compattack` | Comp Attack | ms | 0.1 | 1000.0 | 2.0 | Log |
| 12 `comprelease` | Comp Release | ms | 1.0 | 10000.0 | 50.0 | Log |
| 13 `gatethreshold` | Gate Threshold | dB | -96.0 | 0.0 | -96.0 | Linear |
| 14 `floor` | Floor | dB | -96.0 | 0.0 | -96.0 | Linear |
| 15 `gateattack` | Gate Attack | ms | 0.1 | 1000.0 | 2.0 | Log |
| 16 `gaterelease` | Gate Release | ms | 1.0 | 10000.0 | 30.0 | Log |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| TOTAL | dB | -36.0 | 0.0 |
| OUTPUT | dBFS | -60.0 | 0.0 |
| INPUT | dBFS | -60.0 | 0.0 |
| INPUT | dBFS | -60.0 | 0.0 |
| ATTEN | dB | -30.0 | 0.0 |
| OUTPUT | dBFS | -60.0 | 0.0 |
| LIMITER | dB | -12.0 | 0.0 |
| ENERGY | dBFS | -80.0 | 0.0 |
| COMP | dB | -48.0 | 12.0 |
| GATE | dB | -48.0 | 12.0 |
| OUTPUT | dBFS | -30.0 | 0.0 |

**Producer sweet-spot starting numbers**

| Context | Gate | Press | Ceiling | Reset Peaks |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | -80.0 dB | 0.0 dB | 0.0 dB | 0.0 |
| 808/Bass | -80.0 dB | 0.0 dB | 0.0 dB | 0.0 |
| Acoustic | -80.0 dB | 0.0 dB | 0.0 dB | 0.0 |
| Master | -80.0 dB | 0.0 dB | 0.0 dB | 0.0 |

## Main Rack Engines

### BusGlue

- ParamID count: **8**, Meters: **0**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `threshold` | Threshold | dB | -40.0 | 0.0 | -12.0 | Linear |
| 1 `ratio` | Ratio | - | 0.0 | 2.0 | 1.0 | Choice |
| 2 `attack` | Attack | - | 0.0 | 5.0 | 3.0 | Choice |
| 3 `release` | Release | - | 0.0 | 4.0 | 4.0 | Choice |
| 4 `makeup` | Makeup | dB | 0.0 | 20.0 | 0.0 | Linear |
| 5 `mix` | Mix | % | 0.0 | 100.0 | 0.0 | Linear |
| 6 `schpf` | Sidechain HPF | - | 0.0 | 3.0 | 0.0 | Choice |
| 7 `output` | Output | dB | -18.0 | 18.0 | 0.0 | Linear |

**Producer sweet-spot starting numbers**

| Context | Threshold | Ratio | Attack | Release |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | -18 dB | 1.0 | 3.0 | 4.0 |
| 808/Bass | -14 dB | 1.0 | 3.0 | 4.0 |
| Acoustic | -22 dB | 1.0 | 3.0 | 4.0 |
| Master | -9 dB | 1.0 | 3.0 | 4.0 |

### ColorFx

- ParamID count: **5**, Meters: **0**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `drive` | Drive | % | 0.0 | 100.0 | 0.0 | Linear |
| 1 `bias` | Bias | % | 0.0 | 100.0 | 50.0 | Linear |
| 2 `tone` | Tone | % | -100.0 | 100.0 | 0.0 | Linear |
| 3 `mix` | Mix | % | 0.0 | 100.0 | 0.0 | Linear |
| 4 `output` | Output | dB | -18.0 | 18.0 | 0.0 | Linear |

**Producer sweet-spot starting numbers**

| Context | Drive | Bias | Tone | Mix |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 % | 50.0 % | 0.0 % | 0.0 % |
| 808/Bass | 0.0 % | 50.0 % | 0.0 % | 0.0 % |
| Acoustic | 0.0 % | 50.0 % | 0.0 % | 0.0 % |
| Master | 0.0 % | 50.0 % | 0.0 % | 0.0 % |

### EliteEq

- ParamID count: **13**, Meters: **0**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `on` | On | - | 0.0 | 1.0 | 0.0 | Toggle |
| 1 `gain` | Gain | dB | -30.0 | 30.0 | 0.0 | Linear |
| 2 `q` | Q | - | 0.1 | 18.0 | 1.0 | Log |
| 3 `slope` | Slope | - | 0.0 | 5.0 | 3.0 | Choice |
| 4 `dyn` | Dynamic | - | 0.0 | 1.0 | 0.0 | Toggle |
| 5 `thr` | Threshold | dB | -60.0 | 0.0 | -24.0 | Linear |
| 6 `range` | Range | dB | -24.0 | 24.0 | -6.0 | Linear |
| 7 `att` | Attack | ms | 0.5 | 200.0 | 10.0 | Log |
| 8 `rel` | Release | ms | 10.0 | 2000.0 | 150.0 | Log |
| 9 `output` | Output | dB | -24.0 | 24.0 | 0.0 | Linear |
| 10 `autogain` | Auto Gain | - | 0.0 | 1.0 | 0.0 | Toggle |
| 11 `character` | Character | - | 0.0 | 2.0 | 0.0 | Choice |
| 12 `drive` | Drive | % | 0.0 | 100.0 | 0.0 | Linear |

**Producer sweet-spot starting numbers**

| Context | On | Gain | Q | Slope |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 | 0.0 dB | 1.0 | 3.0 |
| 808/Bass | 0.0 | 0.0 dB | 1.0 | 3.0 |
| Acoustic | 0.0 | 0.0 dB | 1.0 | 3.0 |
| Master | 0.0 | 0.0 dB | 1.0 | 3.0 |

### Hitman

- ParamID count: **23**, Meters: **4**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `mode` | Mode | - | 0.0 | 1.0 | 0.0 | Choice |
| 1 `link` | Link Controls | - | 0.0 | 1.0 | 1.0 | Toggle |
| 2 `input1` | Input 1 | dB | -24.0 | 24.0 | -12.0 | Linear |
| 3 `output1` | Output 1 | dB | -24.0 | 24.0 | 12.0 | Linear |
| 4 `attack1` | Attack 1 | - | 1.0 | 7.0 | 4.0 | Linear |
| 5 `release1` | Release 1 | - | 1.0 | 7.0 | 4.0 | Linear |
| 6 `input2` | Input 2 | dB | -24.0 | 24.0 | -12.0 | Linear |
| 7 `output2` | Output 2 | dB | -24.0 | 24.0 | 12.0 | Linear |
| 8 `attack2` | Attack 2 | - | 1.0 | 7.0 | 4.0 | Linear |
| 9 `release2` | Release 2 | - | 1.0 | 7.0 | 4.0 | Linear |
| 10 `ratio` | Ratio | - | 0.0 | 4.0 | 0.0 | Choice |
| 11 `lookahead` | Lookahead | ms | 0.0 | 2.0 | 0.0 | Linear |
| 12 `sclink` | SC Link | % | 0.0 | 100.0 | 100.0 | Linear |
| 13 `saturation` | Saturation | - | 0.0 | 4.0 | 0.0 | Choice |
| 14 `mix` | Mix | % | 0.0 | 100.0 | 0.0 | Linear |
| 15 `scsource` | SC Source | - | 0.0 | 1.0 | 0.0 | Choice |
| 16 `sceq` | SC EQ | - | 0.0 | 1.0 | 0.0 | Toggle |
| 17 `schpf` | SC High-Pass | Hz | 20.0 | 1000.0 | 20.0 | Log |
| 18 `scbellfreq` | SC Bell Freq | Hz | 100.0 | 10000.0 | 1000.0 | Log |
| 19 `scbellgain` | SC Bell Gain | dB | -18.0 | 18.0 | 0.0 | Linear |
| 20 `scbellq` | SC Bell Q | - | 0.3 | 6.0 | 1.0 | Log |
| 21 `sclpf` | SC Low-Pass | Hz | 1000.0 | 20000.0 | 20000.0 | Log |
| 22 `sclisten` | SC Listen | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| GR 1 | dB | -30.0 | 0.0 |
| GR 2 | dB | -30.0 | 0.0 |
| INPUT | dBFS | -60.0 | 0.0 |
| OUTPUT | dBFS | -60.0 | 0.0 |

**Producer sweet-spot starting numbers**

| Context | Mode | Link Controls | Input 1 | Output 1 |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 | 1.0 | -12.0 dB | 0.0 dB |
| 808/Bass | 0.0 | 1.0 | -12.0 dB | 0.0 dB |
| Acoustic | 0.0 | 1.0 | -12.0 dB | 0.0 dB |
| Master | 0.0 | 1.0 | -12.0 dB | -0.3 dB |

### Limiter

- ParamID count: **6**, Meters: **2**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `input` | Input | dB | 0.0 | 24.0 | 0.0 | Linear |
| 1 `ceiling` | Ceiling | dB | -6.0 | 0.0 | 0.0 | Linear |
| 2 `release` | Release | ms | 10.0 | 1000.0 | 120.0 | Log |
| 3 `autorelease` | Auto Release | - | 0.0 | 1.0 | 1.0 | Toggle |
| 4 `truepeak` | True Peak | - | 0.0 | 1.0 | 1.0 | Toggle |
| 5 `link` | Stereo Link | % | 0.0 | 100.0 | 100.0 | Linear |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| LOUDNESS | LUFS | -40.0 | 0.0 |
| TRUE PEAK | dBTP | -40.0 | 3.0 |

**Producer sweet-spot starting numbers**

| Context | Input | Ceiling | Release | Auto Release |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 dB | 0.0 dB | 120 ms | 1.0 |
| 808/Bass | 0.0 dB | 0.0 dB | 180 ms | 1.0 |
| Acoustic | 0.0 dB | 0.0 dB | 150 ms | 1.0 |
| Master | 0.0 dB | 0.0 dB | 250 ms | 1.0 |

### LoudnessMeter

- ParamID count: **2**, Meters: **5**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `target` | Target | - | 0.0 | 3.0 | 0.0 | Choice |
| 1 `reset` | Reset | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| MOMENTARY | LUFS | -60.0 | 0.0 |
| SHORT-TERM | LUFS | -60.0 | 0.0 |
| INTEGRATED | LUFS | -60.0 | 0.0 |
| RANGE | LU | 0.0 | 30.0 |
| TRUE PEAK | dBTP | -60.0 | 3.0 |

**Producer sweet-spot starting numbers**

| Context | Target | Reset |
|:--------|:-----|:-----|
| Vocals | 0.0 | 0.0 |
| 808/Bass | 0.0 | 0.0 |
| Acoustic | 0.0 | 0.0 |
| Master | 0.0 | 0.0 |

### MoreDynamics

- ParamID count: **13**, Meters: **0**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `threshold` | Threshold | dB | -60.0 | 0.0 | 0.0 | Linear |
| 1 `ratio` | Ratio | :1 | 1.0 | 20.0 | 4.0 | Log |
| 2 `knee` | Knee | dB | 0.0 | 24.0 | 6.0 | Linear |
| 3 `attack` | Attack | ms | 0.1 | 100.0 | 10.0 | Log |
| 4 `release` | Release | ms | 10.0 | 2000.0 | 150.0 | Log |
| 5 `autorelease` | Auto Release | - | 0.0 | 1.0 | 0.0 | Toggle |
| 6 `makeup` | Makeup | dB | 0.0 | 24.0 | 0.0 | Linear |
| 7 `automakeup` | Auto Makeup | - | 0.0 | 1.0 | 0.0 | Toggle |
| 8 `schpf` | Sidechain HPF | - | 0.0 | 4.0 | 0.0 | Choice |
| 9 `mix` | Mix | % | 0.0 | 100.0 | 0.0 | Linear |
| 10 `output` | Output | dB | -18.0 | 18.0 | 0.0 | Linear |
| 11 `tail` | Tail | - | 0.0 | 1.0 | 0.0 | Choice |
| 12 `character` | Character | - | 0.0 | 1.0 | 0.0 | Choice |

**Producer sweet-spot starting numbers**

| Context | Threshold | Ratio | Knee | Attack |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | -18 dB | 4.0 :1 | 6.0 dB | 8 ms |
| 808/Bass | -14 dB | 4.0 :1 | 6.0 dB | 25 ms |
| Acoustic | -22 dB | 4.0 :1 | 6.0 dB | 15 ms |
| Master | -9 dB | 4.0 :1 | 6.0 dB | 30 ms |

### Movement

- ParamID count: **20**, Meters: **0**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `rate` | Rate | Hz | 0.05 | 5.0 | 0.6 | Log |
| 1 `depth` | Depth | % | 0.0 | 100.0 | 0.0 | Linear |
| 2 `delay` | Delay | ms | 5.0 | 30.0 | 12.0 | Linear |
| 3 `voices` | Voices | - | 0.0 | 2.0 | 1.0 | Choice |
| 4 `width` | Width | % | 0.0 | 100.0 | 100.0 | Linear |
| 5 `mix` | Mix | % | 0.0 | 100.0 | 0.0 | Linear |
| 6 `manual` | Manual | ms | 0.1 | 10.0 | 1.5 | Log |
| 7 `feedback` | Feedback | % | -95.0 | 95.0 | 50.0 | Linear |
| 8 `center` | Center | Hz | 200.0 | 4000.0 | 900.0 | Log |
| 9 `stages` | Stages | - | 0.0 | 3.0 | 1.0 | Choice |
| 10 `shape` | Shape | - | 0.0 | 2.0 | 0.0 | Choice |
| 11 `pan` | Auto Pan | - | 0.0 | 1.0 | 0.0 | Toggle |
| 12 `speed` | Speed | - | 0.0 | 1.0 | 0.0 | Choice |
| 13 `drive` | Drive | % | 0.0 | 100.0 | 0.0 | Linear |
| 14 `balance` | Balance | % | -100.0 | 100.0 | 0.0 | Linear |
| 15 `spread` | Spread | % | 0.0 | 100.0 | 80.0 | Linear |
| 16 `type` | Type | - | 0.0 | 2.0 | 0.0 | Choice |
| 17 `cutoff` | Cutoff | Hz | 40.0 | 16000.0 | 800.0 | Log |
| 18 `resonance` | Resonance | - | 0.5 | 10.0 | 2.0 | Log |
| 19 `envelope` | Envelope | % | -100.0 | 100.0 | 50.0 | Linear |

**Producer sweet-spot starting numbers**

| Context | Rate | Depth | Delay | Voices |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.6 Hz | 0.0 % | 12.0 ms | 1.0 |
| 808/Bass | 0.6 Hz | 0.0 % | 12.0 ms | 1.0 |
| Acoustic | 0.6 Hz | 0.0 % | 12.0 ms | 1.0 |
| Master | 0.6 Hz | 0.0 % | 12.0 ms | 1.0 |

### Restorer

- ParamID count: **8**, Meters: **1**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `reduction` | Noise Reduction | /10 | 0.0 | 10.0 | 0.0 | Linear |
| 1 `focus` | Focus | % | -100.0 | 100.0 | 0.0 | Linear |
| 2 `air` | Air Preserve | /10 | 0.0 | 10.0 | 5.0 | Linear |
| 3 `low` | Range Low | Hz | 20.0 | 20000.0 | 20.0 | Log |
| 4 `high` | Range High | Hz | 20.0 | 20000.0 | 20000.0 | Log |
| 5 `adapt` | Adapt | - | 0.0 | 1.0 | 1.0 | Toggle |
| 6 `listen` | Listen | - | 0.0 | 1.0 | 0.0 | Toggle |
| 7 `output` | Output | dB | -24.0 | 12.0 | 0.0 | Linear |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| REMOVED | dB | -30.0 | 0.0 |

**Producer sweet-spot starting numbers**

| Context | Noise Reduction | Focus | Air Preserve | Range Low |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 /10 | 0.0 % | 5.0 /10 | 20.0 Hz |
| 808/Bass | 0.0 /10 | 0.0 % | 5.0 /10 | 20.0 Hz |
| Acoustic | 0.0 /10 | 0.0 % | 5.0 /10 | 20.0 Hz |
| Master | 0.0 /10 | 0.0 % | 5.0 /10 | 20.0 Hz |

### Space

- ParamID count: **17**, Meters: **0**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `predelay` | Pre-Delay | ms | 0.0 | 200.0 | 20.0 | Linear |
| 1 `size` | Size | % | 0.0 | 100.0 | 60.0 | Linear |
| 2 `decay` | Decay | s | 0.5 | 12.0 | 2.5 | Log |
| 3 `damping` | Damping | % | 0.0 | 100.0 | 40.0 | Linear |
| 4 `early` | Early | % | 0.0 | 100.0 | 40.0 | Linear |
| 5 `mod` | Mod | % | 0.0 | 100.0 | 30.0 | Linear |
| 6 `width` | Width | % | 0.0 | 150.0 | 100.0 | Linear |
| 7 `lowcut` | Low Cut | Hz | 20.0 | 500.0 | 80.0 | Log |
| 8 `highcut` | High Cut | Hz | 1000.0 | 20000.0 | 9000.0 | Log |
| 9 `mix` | Mix | % | 0.0 | 100.0 | 0.0 | Linear |
| 10 `diffusion` | Diffusion | % | 0.0 | 100.0 | 80.0 | Linear |
| 11 `division` | Note | - | 0.0 | 7.0 | 2.0 | Choice |
| 12 `bpm` | BPM | - | 60.0 | 200.0 | 120.0 | Linear |
| 13 `time` | Time | ms | 1.0 | 2000.0 | 375.0 | Log |
| 14 `feedback` | Feedback | % | 0.0 | 98.0 | 35.0 | Linear |
| 15 `pingpong` | Ping-Pong | - | 0.0 | 1.0 | 0.0 | Toggle |
| 16 `offset` | Stereo Offset | ms | 0.0 | 30.0 | 0.0 | Linear |

**Producer sweet-spot starting numbers**

| Context | Pre-Delay | Size | Decay | Damping |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 20.0 ms | 60.0 % | 2.5 s | 40.0 % |
| 808/Bass | 20.0 ms | 60.0 % | 2.5 s | 40.0 % |
| Acoustic | 20.0 ms | 60.0 % | 2.5 s | 40.0 % |
| Master | 20.0 ms | 60.0 % | 2.5 s | 40.0 % |

### Specialty

- ParamID count: **11**, Meters: **0**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `mode` | Mode | - | 0.0 | 1.0 | 0.0 | Choice |
| 1 `freq` | Frequency | Hz | 40.0 | 150.0 | 100.0 | Log |
| 2 `amount` | Amount | % | 0.0 | 100.0 | 0.0 | Linear |
| 3 `tone` | Tone | % | 0.0 | 100.0 | 40.0 | Linear |
| 4 `output` | Output | dB | -18.0 | 18.0 | 0.0 | Linear |
| 5 `hpf` | High-Pass | - | 0.0 | 4.0 | 0.0 | Choice |
| 6 `body` | Body (200 Hz) | dB | -6.0 | 6.0 | 0.0 | Linear |
| 7 `compress` | Compress | % | 0.0 | 100.0 | 0.0 | Linear |
| 8 `deess` | De-Ess | % | 0.0 | 100.0 | 0.0 | Linear |
| 9 `presence` | Presence (4 kHz) | dB | -6.0 | 6.0 | 0.0 | Linear |
| 10 `air` | Air (12 kHz) | dB | 0.0 | 8.0 | 0.0 | Linear |

**Producer sweet-spot starting numbers**

| Context | Mode | Frequency | Amount | Tone |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 | 120 Hz / 3 kHz / 10 kHz | 0.0 % | 40.0 % |
| 808/Bass | 0.0 | 40 Hz / 80 Hz / 2 kHz | 0.0 % | 40.0 % |
| Acoustic | 0.0 | 80 Hz / 1.2 kHz / 8 kHz | 0.0 % | 40.0 % |
| Master | 0.0 | 60 Hz / 300 Hz / 8 kHz | 0.0 % | 40.0 % |

### Tape

- ParamID count: **8**, Meters: **2**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `input` | Input | dB | -12.0 | 18.0 | 0.0 | Linear |
| 1 `speed` | Speed | - | 0.0 | 1.0 | 0.0 | Choice |
| 2 `bump` | Head Bump | % | 0.0 | 100.0 | 0.0 | Linear |
| 3 `wow` | Wow & Flutter | % | 0.0 | 100.0 | 0.0 | Linear |
| 4 `hiss` | Hiss | % | 0.0 | 100.0 | 0.0 | Linear |
| 5 `autotrim` | Auto Trim | - | 0.0 | 1.0 | 1.0 | Toggle |
| 6 `output` | Output | dB | -18.0 | 18.0 | 0.0 | Linear |
| 7 `vucal` | VU Zero | - | 0.0 | 3.0 | 2.0 | Choice |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| VU L | dB | -40.0 | 6.0 |
| VU R | dB | -40.0 | 6.0 |

**Producer sweet-spot starting numbers**

| Context | Input | Speed | Head Bump | Wow & Flutter |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 dB | 0.0 | 0.0 % | 0.0 % |
| 808/Bass | 0.0 dB | 0.0 | 0.0 % | 0.0 % |
| Acoustic | 0.0 dB | 0.0 | 0.0 % | 0.0 % |
| Master | 0.0 dB | 0.0 | 0.0 % | 0.0 % |

### Tools

- ParamID count: **18**, Meters: **1**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `width` | Width | % | 0.0 | 200.0 | 100.0 | Linear |
| 1 `monobass` | Mono Bass | - | 0.0 | 4.0 | 0.0 | Choice |
| 2 `balance` | Balance | % | -100.0 | 100.0 | 0.0 | Linear |
| 3 `output` | Output | dB | -18.0 | 18.0 | 0.0 | Linear |
| 4 `rotation` | Aim | deg | -45.0 | 45.0 | 0.0 | Linear |
| 5 `asymmetry` | Center Shift | % | -100.0 | 100.0 | 0.0 | Linear |
| 6 `shuffle` | Low Widen | % | 0.0 | 100.0 | 0.0 | Linear |
| 7 `shufflefreq` | Widen Below | Hz | 350.0 | 1400.0 | 600.0 | Log |
| 8 `basstrim` | Low Trim | dB | -12.0 | 12.0 | 0.0 | Linear |
| 9 `inputmode` | Input | - | 0.0 | 1.0 | 0.0 | Choice |
| 10 `polarityl` | Polarity L | - | 0.0 | 1.0 | 0.0 | Toggle |
| 11 `polarityr` | Polarity R | - | 0.0 | 1.0 | 0.0 | Toggle |
| 12 `swap` | Swap | - | 0.0 | 1.0 | 0.0 | Toggle |
| 13 `metermode` | Meter | - | 0.0 | 1.0 | 0.0 | Choice |
| 14 `freq` | Frequency | Hz | 1000.0 | 10000.0 | 3000.0 | Log |
| 15 `drive` | Drive | % | 0.0 | 100.0 | 0.0 | Linear |
| 16 `mix` | Mix | % | 0.0 | 100.0 | 0.0 | Linear |
| 17 `mode` | Mode | - | 0.0 | 1.0 | 0.0 | Choice |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| WIDTH | dB | -40.0 | 6.0 |

**Producer sweet-spot starting numbers**

| Context | Width | Mono Bass | Balance | Output |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 100.0 % | 0.0 | 0.0 % | 0.0 dB |
| 808/Bass | 100.0 % | 0.0 | 0.0 % | 0.0 dB |
| Acoustic | 100.0 % | 0.0 | 0.0 % | 0.0 dB |
| Master | 100.0 % | 0.0 | 0.0 % | -0.3 dB |

### TubeEq

- ParamID count: **12**, Meters: **0**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `lowfreq` | Low Frequency | - | 0.0 | 3.0 | 2.0 | Choice |
| 1 `lowboost` | Low Boost | /10 | 0.0 | 10.0 | 0.0 | Linear |
| 2 `lowatten` | Low Atten | /10 | 0.0 | 10.0 | 0.0 | Linear |
| 3 `highfreq` | High Frequency | - | 0.0 | 6.0 | 4.0 | Choice |
| 4 `highboost` | High Boost | /10 | 0.0 | 10.0 | 0.0 | Linear |
| 5 `bandwidth` | Bandwidth | /10 | 1.0 | 10.0 | 5.0 | Linear |
| 6 `highatten` | High Atten | /10 | 0.0 | 10.0 | 0.0 | Linear |
| 7 `attensel` | Atten Select | - | 0.0 | 2.0 | 1.0 | Choice |
| 8 `drive` | Tube Drive | % | 0.0 | 100.0 | 0.0 | Linear |
| 9 `output` | Output | dB | -18.0 | 18.0 | 0.0 | Linear |
| 10 `eqin` | EQ | - | 0.0 | 1.0 | 1.0 | Toggle |
| 11 `analog` | Hum | - | 0.0 | 2.0 | 0.0 | Choice |

**Producer sweet-spot starting numbers**

| Context | Low Frequency | Low Boost | Low Atten | High Frequency |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 2.0 | 0.0 /10 | 0.0 /10 | 4.0 |
| 808/Bass | 2.0 | 0.0 /10 | 0.0 /10 | 4.0 |
| Acoustic | 2.0 | 0.0 /10 | 0.0 /10 | 4.0 |
| Master | 2.0 | 0.0 /10 | 0.0 /10 | 4.0 |

## Maxim - Loudness / Mastering Limiters

### BigShot

- ParamID count: **6**, Meters: **2**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `threshold` | Threshold | dB | -30.0 | 0.0 | 0.0 | Linear |
| 1 `ceiling` | Ceiling | dB | -30.0 | 0.0 | 0.0 | Linear |
| 2 `autorelease` | Auto Release | - | 0.0 | 1.0 | 1.0 | Toggle |
| 3 `quantize` | Bit Depth | - | 0.0 | 4.0 | 0.0 | Choice |
| 4 `dither` | Dither | - | 0.0 | 2.0 | 2.0 | Choice |
| 5 `shaping` | Noise Shape | - | 0.0 | 3.0 | 1.0 | Choice |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| MOST OFF | dB | -30.0 | 0.0 |
| INPUT | dBFS | -60.0 | 3.0 |

**Producer sweet-spot starting numbers**

| Context | Threshold | Ceiling | Auto Release | Bit Depth |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | -18 dB | 0.0 dB | 1.0 | 0.0 |
| 808/Bass | -14 dB | 0.0 dB | 1.0 | 0.0 |
| Acoustic | -22 dB | 0.0 dB | 1.0 | 0.0 |
| Master | -9 dB | 0.0 dB | 1.0 | 0.0 |

### LastWord

- ParamID count: **11**, Meters: **2**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `inputl` | Input Left | dB | -60.0 | 0.0 | 0.0 | Linear |
| 1 `inputr` | Input Right | dB | -60.0 | 0.0 | 0.0 | Linear |
| 2 `inputlink` | Input Link | - | 0.0 | 1.0 | 1.0 | Toggle |
| 3 `threshold` | Threshold | dB | -30.0 | 0.0 | 0.0 | Linear |
| 4 `ceiling` | Ceiling | dB | -30.0 | 0.0 | 0.0 | Linear |
| 5 `release` | Release | ms | 0.01 | 1000.0 | 100.0 | Log |
| 6 `autorelease` | Auto Release | - | 0.0 | 1.0 | 0.0 | Toggle |
| 7 `domain` | Peak Mode | - | 0.0 | 2.0 | 0.0 | Choice |
| 8 `quantize` | Bit Depth | - | 0.0 | 5.0 | 0.0 | Choice |
| 9 `dither` | Dither | - | 0.0 | 2.0 | 2.0 | Choice |
| 10 `shaping` | Noise Shape | - | 0.0 | 3.0 | 3.0 | Choice |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| IN LEFT | dBFS | -60.0 | 3.0 |
| IN RIGHT | dBFS | -60.0 | 3.0 |

**Producer sweet-spot starting numbers**

| Context | Input Left | Input Right | Input Link | Threshold |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 dB | 0.0 dB | 1.0 | -18 dB |
| 808/Bass | 0.0 dB | 0.0 dB | 1.0 | -14 dB |
| Acoustic | 0.0 dB | 0.0 dB | 1.0 | -22 dB |
| Master | 0.0 dB | 0.0 dB | 1.0 | -9 dB |

### SweetSixteen

- ParamID count: **8**, Meters: **6**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `threshold` | Threshold | dB | -30.0 | 0.0 | 0.0 | Linear |
| 1 `ceiling` | Ceiling | dB | -30.0 | 0.0 | 0.0 | Linear |
| 2 `link` | Link | - | 0.0 | 1.0 | 0.0 | Toggle |
| 3 `release` | Release | x | 0.1 | 10.0 | 1.0 | Log |
| 4 `separation` | Band Freedom | - | 0.0 | 2.0 | 1.0 | Choice |
| 5 `quantize` | Bit Depth | - | 0.0 | 4.0 | 0.0 | Choice |
| 6 `dither` | Dither | - | 0.0 | 2.0 | 2.0 | Choice |
| 7 `shaping` | Noise Shape | - | 0.0 | 3.0 | 1.0 | Choice |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| BAND 1 | dB | -30.0 | 0.0 |
| BAND 2 | dB | -30.0 | 0.0 |
| BAND 3 | dB | -30.0 | 0.0 |
| BAND 4 | dB | -30.0 | 0.0 |
| BAND 5 | dB | -30.0 | 0.0 |
| BAND 6 | dB | -30.0 | 0.0 |

**Producer sweet-spot starting numbers**

| Context | Threshold | Ceiling | Link | Release |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | -18 dB | 0.0 dB | 0.0 | 1.0 x |
| 808/Bass | -14 dB | 0.0 dB | 0.0 | 1.0 x |
| Acoustic | -22 dB | 0.0 dB | 0.0 | 1.0 x |
| Master | -9 dB | 0.0 dB | 0.0 | 1.0 x |

## Staging - Channel Strips / Core Mixing

### AirEmber

- ParamID count: **7**, Meters: **3**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `air_gain` | AIR GAIN | dB | 0.0 | 12.0 | 0.0 | Linear |
| 1 `air_freq` | AIR FREQ | Hz | 8000.0 | 20000.0 | 12000.0 | Log |
| 2 `ember_drive` | EMBER DRIVE | % | 0.0 | 100.0 | 0.0 | Linear |
| 3 `softness` | SOFTNESS | % | 0.0 | 100.0 | 50.0 | Linear |
| 4 `mix` | MIX | % | 0.0 | 100.0 | 100.0 | Linear |
| 5 `output` | OUTPUT | dB | -12.0 | 12.0 | 0.0 | Linear |
| 6 `bypass` | MASTER BYPASS | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| IN | dB | -60.0 | 6.0 |
| OUT | dB | -60.0 | 6.0 |
| AIR ADDED | dB | -60.0 | 0.0 |

**Producer sweet-spot starting numbers**

| Context | AIR GAIN | AIR FREQ | EMBER DRIVE | SOFTNESS |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 dB | 120 Hz / 3 kHz / 10 kHz | 0.0 % | 50.0 % |
| 808/Bass | 0.0 dB | 40 Hz / 80 Hz / 2 kHz | 0.0 % | 50.0 % |
| Acoustic | 0.0 dB | 80 Hz / 1.2 kHz / 8 kHz | 0.0 % | 50.0 % |
| Master | 0.0 dB | 60 Hz / 300 Hz / 8 kHz | 0.0 % | 50.0 % |

### BandCouncil

- ParamID count: **14**, Meters: **3**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `low_xover` | LOW XOVER | Hz | 40.0 | 1000.0 | 150.0 | Log |
| 1 `mid_xover` | MID XOVER | Hz | 200.0 | 6000.0 | 1500.0 | Log |
| 2 `high_xover` | HIGH XOVER | Hz | 1500.0 | 16000.0 | 6000.0 | Log |
| 3 `xover_q` | XOVER Q | - | 0.5 | 1.2 | 0.7071 | Linear |
| 4 `master_thr` | MASTER THRESHOLD | dB | -30.0 | 30.0 | 0.0 | Linear |
| 5 `master_gain` | MASTER GAIN | dB | -18.0 | 18.0 | 0.0 | Linear |
| 6 `master_range` | MASTER RANGE | dB | -24.0 | 24.0 | 0.0 | Linear |
| 7 `master_attack` | MASTER ATTACK | % | 10.0 | 1000.0 | 100.0 | Log |
| 8 `master_release` | MASTER RELEASE | % | 10.0 | 1000.0 | 100.0 | Log |
| 9 `release_mode` | RELEASE MODE | - | 0.0 | 1.0 | 1.0 | Choice |
| 10 `behavior` | BEHAVIOR | - | 0.0 | 1.0 | 1.0 | Choice |
| 11 `knee` | KNEE | - | 0.0 | 1.0 | 0.0 | Choice |
| 12 `output` | OUTPUT | dB | -18.0 | 18.0 | 0.0 | Linear |
| 13 `bypass` | MASTER BYPASS | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| OUTPUT L | dBFS | -60.0 | 0.0 |
| OUTPUT R | dBFS | -60.0 | 0.0 |
| CLIP | - | 0.0 | 1.0 |

**Producer sweet-spot starting numbers**

| Context | LOW XOVER | MID XOVER | HIGH XOVER | XOVER Q |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 150.0 Hz | 1500.0 Hz | 6000.0 Hz | 0.7071 |
| 808/Bass | 150.0 Hz | 1500.0 Hz | 6000.0 Hz | 0.7071 |
| Acoustic | 150.0 Hz | 1500.0 Hz | 6000.0 Hz | 0.7071 |
| Master | 150.0 Hz | 1500.0 Hz | 6000.0 Hz | 0.7071 |

### BandMotion

- ParamID count: **4**, Meters: **2**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `release_mode` | RELEASE MODE | - | 0.0 | 1.0 | 1.0 | Choice |
| 1 `mix` | MIX | % | 0.0 | 100.0 | 100.0 | Linear |
| 2 `output` | OUTPUT | dB | -18.0 | 18.0 | 0.0 | Linear |
| 3 `bypass` | MASTER BYPASS | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| OUTPUT | dBFS | -60.0 | 0.0 |
| SC INPUT | dBFS | -60.0 | 0.0 |

**Producer sweet-spot starting numbers**

| Context | RELEASE MODE | MIX | OUTPUT | MASTER BYPASS |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 1.0 | 100.0 % | 0.0 dB | 0.0 |
| 808/Bass | 1.0 | 100.0 % | 0.0 dB | 0.0 |
| Acoustic | 1.0 | 100.0 % | 0.0 dB | 0.0 |
| Master | 1.0 | 100.0 % | -0.3 dB | 0.0 |

### BassBeacon

- ParamID count: **10**, Meters: **3**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `sub_gain` | SUB GAIN | dB | 0.0 | 12.0 | 0.0 | Linear |
| 1 `freq` | FREQ | Hz | 30.0 | 120.0 | 60.0 | Log |
| 2 `harmonics` | HARMONICS | % | 0.0 | 100.0 | 0.0 | Linear |
| 3 `tight_hpf_on` | TIGHT HPF | - | 0.0 | 1.0 | 0.0 | Toggle |
| 4 `tight_hpf_freq` | TIGHT HPF FREQ | Hz | 20.0 | 50.0 | 30.0 | Log |
| 5 `mono_below_on` | MONO BELOW | - | 0.0 | 1.0 | 0.0 | Toggle |
| 6 `mono_below_freq` | MONO BELOW FREQ | Hz | 60.0 | 200.0 | 100.0 | Log |
| 7 `mix` | MIX | % | 0.0 | 100.0 | 100.0 | Linear |
| 8 `output` | OUTPUT | dB | -12.0 | 12.0 | 0.0 | Linear |
| 9 `bypass` | MASTER BYPASS | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| ORIGINAL BASS | dB | -60.0 | 0.0 |
| CREATED HARMONICS | dB | -60.0 | 0.0 |
| OUT | dB | -60.0 | 6.0 |

**Producer sweet-spot starting numbers**

| Context | SUB GAIN | FREQ | HARMONICS | TIGHT HPF |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 dB | 120 Hz / 3 kHz / 10 kHz | 0.0 % | 0.0 |
| 808/Bass | 0.0 dB | 40 Hz / 80 Hz / 2 kHz | 0.0 % | 0.0 |
| Acoustic | 0.0 dB | 80 Hz / 1.2 kHz / 8 kHz | 0.0 % | 0.0 |
| Master | 0.0 dB | 60 Hz / 300 Hz / 8 kHz | 0.0 % | 0.0 |

### BusFoundry

- ParamID count: **18**, Meters: **3**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `threshold` | THRESHOLD | dB | -40.0 | 10.0 | 0.0 | Linear |
| 1 `makeup` | OUTPUT MAKEUP | dB | -24.0 | 24.0 | 0.0 | Linear |
| 2 `auto_makeup` | MAKEUP MODE | - | 0.0 | 1.0 | 1.0 | Choice |
| 3 `attack` | ATTACK | - | 0.0 | 6.0 | 3.0 | Choice |
| 4 `ratio` | RATIO | - | 0.0 | 6.0 | 3.0 | Choice |
| 5 `release` | RELEASE | - | 0.0 | 6.0 | 3.0 | Choice |
| 6 `var_release` | VARIABLE RELEASE | s | 0.05 | 3.0 | 0.5 | Log |
| 7 `knee` | KNEE | - | 0.0 | 2.0 | 0.0 | Choice |
| 8 `weight` | DETECTOR WEIGHT | - | 0.0 | 2.0 | 0.0 | Choice |
| 9 `topology` | TOPOLOGY | - | 0.0 | 1.0 | 1.0 | Choice |
| 10 `link` | STEREO LINK | - | 0.0 | 6.0 | 6.0 | Choice |
| 11 `link_filter` | LINK FILTER | - | 0.0 | 3.0 | 0.0 | Choice |
| 12 `analog` | ANALOG | - | 0.0 | 1.0 | 0.0 | Toggle |
| 13 `comp_in` | COMP IN | - | 0.0 | 1.0 | 0.0 | Choice |
| 14 `ext_sc` | EXT SIDECHAIN | - | 0.0 | 2.0 | 0.0 | Choice |
| 15 `meter` | METER | - | 0.0 | 2.0 | 1.0 | Choice |
| 16 `clip_reset` | CLIP RESET | - | 0.0 | 1.0 | 0.0 | Toggle |
| 17 `bypass` | MASTER BYPASS | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| GR LEFT | dB | -30.0 | 0.0 |
| GR RIGHT | dB | -30.0 | 0.0 |
| CLIP | - | 0.0 | 1.0 |

**Producer sweet-spot starting numbers**

| Context | THRESHOLD | OUTPUT MAKEUP | MAKEUP MODE | ATTACK |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | -18 dB | 0.0 dB | 1.0 | 3.0 |
| 808/Bass | -14 dB | 0.0 dB | 1.0 | 3.0 |
| Acoustic | -22 dB | 0.0 dB | 1.0 | 3.0 |
| Master | -9 dB | 0.0 dB | 1.0 | 3.0 |

### ChamberPlate

- ParamID count: **43**, Meters: **4**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `chamber_in_l` | CHAMBER INPUT L | dB | -24.0 | 12.0 | 0.0 | Linear |
| 1 `chamber_in_r` | CHAMBER INPUT R | dB | -24.0 | 12.0 | 0.0 | Linear |
| 2 `top_cut` | INPUT TOP CUT | Hz | 1000.0 | 20000.0 | 20000.0 | Log |
| 3 `bass_cut` | INPUT BASS CUT | Hz | 20.0 | 1000.0 | 20.0 | Log |
| 4 `bell_freq` | INPUT BELL FREQ | Hz | 200.0 | 8000.0 | 1000.0 | Log |
| 5 `bell_gain` | INPUT BELL GAIN | dB | -12.0 | 12.0 | 0.0 | Linear |
| 6 `tape_left` | TAPE DELAY LEFT | ms | 1.0 | 2000.0 | 120.0 | Log |
| 7 `tape_right` | TAPE DELAY RIGHT | ms | 1.0 | 2000.0 | 180.0 | Log |
| 8 `tape_link` | TAPE LINK | - | 0.0 | 1.0 | 0.0 | Toggle |
| 9 `tape_sync` | TAPE SYNC | - | 0.0 | 1.0 | 0.0 | Toggle |
| 10 `feedback` | FEEDBACK | % | 0.0 | 95.0 | 0.0 | Linear |
| 11 `drive` | DRIVE | - | 0.0 | 100.0 | 0.0 | Linear |
| 12 `modulation` | MODULATION | - | 0.0 | 100.0 | 0.0 | Linear |
| 13 `fb_top_cut` | FEEDBACK TOP CUT | Hz | 1000.0 | 20000.0 | 20000.0 | Log |
| 14 `fb_bass_cut` | FEEDBACK BASS CUT | Hz | 20.0 | 1000.0 | 20.0 | Log |
| 15 `fb_mid_gain` | FEEDBACK MID GAIN | dB | -12.0 | 12.0 | 0.0 | Linear |
| 16 `room` | ROOM | - | 0.0 | 2.0 | 1.0 | Choice |
| 17 `speaker` | SPEAKER TYPE | - | 0.0 | 2.0 | 1.0 | Choice |
| 18 `facing` | FACING | - | 0.0 | 1.0 | 0.0 | Choice |
| 19 `mic_type` | MIC TYPE | - | 0.0 | 2.0 | 1.0 | Choice |
| 20 `mic_position` | MIC POSITION | % | 0.0 | 100.0 | 50.0 | Linear |
| 21 `time_mult` | TIME MULTIPLIER | x | 0.25 | 4.0 | 1.0 | Log |
| 22 `tape_on` | TAPE ON | - | 0.0 | 1.0 | 1.0 | Toggle |
| 23 `chamber_on` | CHAMBER ON | - | 0.0 | 1.0 | 1.0 | Toggle |
| 24 `balance` | CHAMBER / TAPE BALANCE | % | 0.0 | 100.0 | 50.0 | Linear |
| 25 `chamber_mix` | CHAMBER WET / DRY | % | 0.0 | 100.0 | 0.0 | Linear |
| 26 `chamber_out` | CHAMBER OUTPUT | dB | -24.0 | 12.0 | 0.0 | Linear |
| 27 `plate_in_l` | PLATE INPUT L | dB | -24.0 | 12.0 | 0.0 | Linear |
| 28 `plate_in_r` | PLATE INPUT R | dB | -24.0 | 12.0 | 0.0 | Linear |
| 29 `plate_in_link` | PLATE INPUT LINK | - | 0.0 | 1.0 | 1.0 | Toggle |
| 30 `character` | PLATE CHARACTER | - | 0.0 | 3.0 | 0.0 | Choice |
| 31 `plate_out_l` | PLATE OUTPUT L | dB | -24.0 | 12.0 | 0.0 | Linear |
| 32 `plate_out_r` | PLATE OUTPUT R | dB | -24.0 | 12.0 | 0.0 | Linear |
| 33 `plate_out_link` | PLATE OUTPUT LINK | - | 0.0 | 1.0 | 1.0 | Toggle |
| 34 `damper` | DAMPER | - | 0.0 | 10.0 | 0.0 | Linear |
| 35 `plate_bass_cut` | PLATE BASS CUT | - | 0.0 | 100.0 | 0.0 | Linear |
| 36 `plate_drive` | PLATE DRIVE | - | 0.0 | 100.0 | 0.0 | Linear |
| 37 `analog_noise` | ANALOG NOISE | - | 0.0 | 100.0 | 0.0 | Linear |
| 38 `treble` | TREBLE | dB | -12.0 | 12.0 | 0.0 | Linear |
| 39 `predelay` | PREDELAY | ms | 0.0 | 250.0 | 0.0 | Linear |
| 40 `plate_mix` | PLATE WET / DRY | % | 0.0 | 100.0 | 0.0 | Linear |
| 41 `crosstalk` | CROSSTALK | % | 0.0 | 100.0 | 0.0 | Linear |
| 42 `bypass` | MASTER BYPASS | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| CHAMBER OUT | dBFS | -60.0 | 0.0 |
| CHAMBER CLIP | - | 0.0 | 1.0 |
| PLATE OUT | dBFS | -60.0 | 0.0 |
| PLATE CLIP | - | 0.0 | 1.0 |

**Producer sweet-spot starting numbers**

| Context | CHAMBER INPUT L | CHAMBER INPUT R | INPUT TOP CUT | INPUT BASS CUT |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 dB | 0.0 dB | 20000.0 Hz | 20.0 Hz |
| 808/Bass | 0.0 dB | 0.0 dB | 20000.0 Hz | 20.0 Hz |
| Acoustic | 0.0 dB | 0.0 dB | 20000.0 Hz | 20.0 Hz |
| Master | 0.0 dB | 0.0 dB | 20000.0 Hz | 20.0 Hz |

### ChannelMatrix

- ParamID count: **80**, Meters: **7**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `slot1` | ORDER 1 | - | 0.0 | 4.0 | 0.0 | Choice |
| 1 `slot2` | ORDER 2 | - | 0.0 | 4.0 | 1.0 | Choice |
| 2 `slot3` | ORDER 3 | - | 0.0 | 4.0 | 2.0 | Choice |
| 3 `slot4` | ORDER 4 | - | 0.0 | 4.0 | 3.0 | Choice |
| 4 `slot5` | ORDER 5 | - | 0.0 | 4.0 | 4.0 | Choice |
| 5 `pre_enable` | PRE ENABLE | - | 0.0 | 1.0 | 1.0 | Toggle |
| 6 `pre_mode` | PRE STEREO / M-S | - | 0.0 | 1.0 | 0.0 | Choice |
| 7 `sat_amount` | SATURATION AMOUNT | % | 0.0 | 100.0 | 0.0 | Linear |
| 8 `sat_type` | SATURATION TYPE | - | 0.0 | 3.0 | 0.0 | Choice |
| 9 `hp_freq` | HP FREQ | Hz | 20.0 | 1000.0 | 20.0 | Log |
| 10 `lp_freq` | LP FREQ | Hz | 1000.0 | 20000.0 | 20000.0 | Log |
| 11 `slope` | SLOPE | - | 0.0 | 3.0 | 1.0 | Choice |
| 12 `resonance` | RESONANCE | - | 0.5 | 4.0 | 0.7 | Log |
| 13 `low_bump` | LOW BUMP | - | 0.0 | 2.0 | 0.0 | Choice |
| 14 `eq_enable` | EQ ENABLE | - | 0.0 | 1.0 | 1.0 | Toggle |
| 15 `low_type` | LOW SHELF / BELL | - | 0.0 | 1.0 | 0.0 | Choice |
| 16 `low_freq` | LOW FREQ | Hz | 20.0 | 500.0 | 100.0 | Log |
| 17 `low_gain` | LOW GAIN | dB | -18.0 | 18.0 | 0.0 | Linear |
| 18 `low_q` | LOW Q | - | 0.3 | 4.0 | 0.7 | Log |
| 19 `lowmid_type` | LOW-MID TYPE | - | 0.0 | 2.0 | 2.0 | Choice |
| 20 `lowmid_freq` | LOW-MID FREQ | Hz | 100.0 | 2000.0 | 400.0 | Log |
| 21 `lowmid_gain` | LOW-MID GAIN | dB | -18.0 | 18.0 | 0.0 | Linear |
| 22 `lowmid_q` | LOW-MID Q | - | 0.3 | 8.0 | 1.0 | Log |
| 23 `highmid_type` | HIGH-MID TYPE | - | 0.0 | 2.0 | 2.0 | Choice |
| 24 `highmid_freq` | HIGH-MID FREQ | Hz | 800.0 | 8000.0 | 2500.0 | Log |
| 25 `highmid_gain` | HIGH-MID GAIN | dB | -18.0 | 18.0 | 0.0 | Linear |
| 26 `highmid_q` | HIGH-MID Q | - | 0.3 | 8.0 | 1.0 | Log |
| 27 `high_type` | HIGH SHELF / BELL | - | 0.0 | 1.0 | 0.0 | Choice |
| 28 `high_freq` | HIGH FREQ | Hz | 2000.0 | 20000.0 | 10000.0 | Log |
| 29 `high_gain` | HIGH GAIN | dB | -18.0 | 18.0 | 0.0 | Linear |
| 30 `high_q` | HIGH Q | - | 0.3 | 4.0 | 0.7 | Log |
| 31 `dyn_enable` | DUAL DYNAMICS ENABLE | - | 0.0 | 1.0 | 1.0 | Toggle |
| 32 `dyn_mode` | DUAL DYNAMICS STEREO / DUAL / M-S | - | 0.0 | 2.0 | 0.0 | Choice |
| 33 `band1_mode` | BAND 1 MODE | - | 0.0 | 2.0 | 0.0 | Choice |
| 34 `band1_freq` | BAND 1 FREQ | Hz | 20.0 | 20000.0 | 200.0 | Log |
| 35 `band1_thresh` | BAND 1 THRESH | dB | -60.0 | 0.0 | 0.0 | Linear |
| 36 `band1_listen` | BAND 1 LISTEN | - | 0.0 | 1.0 | 0.0 | Toggle |
| 37 `band1_output` | BAND 1 OUTPUT | dB | -12.0 | 12.0 | 0.0 | Linear |
| 38 `band2_mode` | BAND 2 MODE | - | 0.0 | 2.0 | 0.0 | Choice |
| 39 `band2_freq` | BAND 2 FREQ | Hz | 20.0 | 20000.0 | 4000.0 | Log |
| 40 `band2_thresh` | BAND 2 THRESH | dB | -60.0 | 0.0 | 0.0 | Linear |
| 41 `band2_listen` | BAND 2 LISTEN | - | 0.0 | 1.0 | 0.0 | Toggle |
| 42 `band2_output` | BAND 2 OUTPUT | dB | -12.0 | 12.0 | 0.0 | Linear |
| 43 `comp_enable` | COMPRESSOR ENABLE | - | 0.0 | 1.0 | 1.0 | Toggle |
| 44 `comp_mode` | COMPRESSOR STEREO / DUAL / M-S | - | 0.0 | 2.0 | 0.0 | Choice |
| 45 `comp_type` | COMPRESSOR TYPE | - | 0.0 | 3.0 | 0.0 | Choice |
| 46 `comp_threshold` | COMP THRESHOLD | dB | -60.0 | 0.0 | 0.0 | Linear |
| 47 `comp_ratio` | COMP RATIO | :1 | 1.0 | 20.0 | 1.0 | Log |
| 48 `comp_attack` | COMP ATTACK | ms | 0.05 | 100.0 | 10.0 | Log |
| 49 `comp_release` | COMP RELEASE | ms | 10.0 | 2000.0 | 150.0 | Log |
| 50 `comp_mix` | COMP MIX | % | 0.0 | 100.0 | 0.0 | Linear |
| 51 `comp_output` | COMP OUTPUT | dB | -12.0 | 24.0 | 0.0 | Linear |
| 52 `comp_sc_type` | COMP SIDECHAIN FILTER | - | 0.0 | 2.0 | 2.0 | Choice |
| 53 `comp_sc_freq` | COMP SIDECHAIN FREQ | Hz | 20.0 | 10000.0 | 20.0 | Log |
| 54 `comp_sc_q` | COMP SIDECHAIN Q | - | 0.3 | 4.0 | 0.7 | Log |
| 55 `comp_sc_listen` | COMP SIDECHAIN LISTEN | - | 0.0 | 1.0 | 0.0 | Toggle |
| 56 `comp_ext_sc` | COMP EXTERNAL SIDECHAIN | - | 0.0 | 1.0 | 0.0 | Toggle |
| 57 `gate_enable` | GATE ENABLE | - | 0.0 | 1.0 | 0.0 | Toggle |
| 58 `gate_mode` | GATE STEREO / DUAL / M-S | - | 0.0 | 2.0 | 0.0 | Choice |
| 59 `gate_type` | GATE / EXPAND | - | 0.0 | 1.0 | 0.0 | Choice |
| 60 `gate_threshold` | GATE THRESHOLD | dB | -80.0 | 0.0 | -60.0 | Linear |
| 61 `gate_floor` | GATE FLOOR | dB | -80.0 | 0.0 | -60.0 | Linear |
| 62 `gate_close` | GATE CLOSE | dB | -80.0 | 0.0 | -60.0 | Linear |
| 63 `gate_attack` | GATE ATTACK | ms | 0.01 | 50.0 | 1.0 | Log |
| 64 `gate_release` | GATE RELEASE | ms | 5.0 | 2000.0 | 100.0 | Log |
| 65 `gate_sc_hp` | GATE SIDECHAIN HP | Hz | 20.0 | 2000.0 | 20.0 | Log |
| 66 `gate_sc_lp` | GATE SIDECHAIN LP | Hz | 500.0 | 20000.0 | 20000.0 | Log |
| 67 `gate_sc_listen` | GATE SIDECHAIN LISTEN | - | 0.0 | 1.0 | 0.0 | Toggle |
| 68 `gate_link` | GATE SIDECHAIN LINK | - | 0.0 | 1.0 | 1.0 | Toggle |
| 69 `gate_ext_sc` | GATE EXTERNAL SIDECHAIN | - | 0.0 | 1.0 | 0.0 | Toggle |
| 70 `input` | INPUT | dB | -24.0 | 24.0 | 0.0 | Linear |
| 71 `output` | OUTPUT | dB | -24.0 | 24.0 | 0.0 | Linear |
| 72 `width` | WIDTH | % | 0.0 | 200.0 | 100.0 | Linear |
| 73 `monitor` | MONITOR | - | 0.0 | 5.0 | 0.0 | Choice |
| 74 `limiter` | LIMITER | - | 0.0 | 1.0 | 1.0 | Toggle |
| 75 `polarity` | POLARITY | - | 0.0 | 1.0 | 0.0 | Toggle |
| 76 `peak_reset` | PEAK RESET | - | 0.0 | 1.0 | 0.0 | Toggle |
| 77 `vu_source` | VU SOURCE | - | 0.0 | 2.0 | 0.0 | Choice |
| 78 `vu_trim` | VU SOURCE TRIM | dB | -12.0 | 12.0 | 0.0 | Linear |
| 79 `bypass` | MASTER BYPASS | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| PEAK L | dBFS | -60.0 | 0.0 |
| PEAK R | dBFS | -60.0 | 0.0 |
| BAND 1 GR | dB | -30.0 | 0.0 |
| BAND 2 GR | dB | -30.0 | 0.0 |
| COMP GR | dB | -30.0 | 0.0 |
| GATE GR | dB | -80.0 | 0.0 |
| LIMITER GR | dB | -30.0 | 0.0 |

**Producer sweet-spot starting numbers**

| Context | ORDER 1 | ORDER 2 | ORDER 3 | ORDER 4 |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 | 1.0 | 2.0 | 3.0 |
| 808/Bass | 0.0 | 1.0 | 2.0 | 3.0 |
| Acoustic | 0.0 | 1.0 | 2.0 | 3.0 |
| Master | 0.0 | 1.0 | 2.0 | 3.0 |

### ChoirForge

- ParamID count: **23**, Meters: **5**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `key` | KEY | - | 0.0 | 11.0 | 0.0 | Choice |
| 1 `scale` | SCALE | - | 0.0 | 4.0 | 1.0 | Choice |
| 2 `harmony_mode` | HARMONY MODE | - | 0.0 | 2.0 | 0.0 | Choice |
| 3 `chord` | CHORD | - | 0.0 | 3.0 | 0.0 | Choice |
| 4 `lock` | LOCK | - | 0.0 | 1.0 | 0.0 | Toggle |
| 5 `time_tolerance` | TIME TOLERANCE | ms | 0.0 | 100.0 | 25.0 | Linear |
| 6 `cents_tolerance` | CENTS TOLERANCE | cents | 0.0 | 50.0 | 15.0 | Linear |
| 7 `glide` | GLIDE | ms | 0.0 | 500.0 | 80.0 | Linear |
| 8 `formant_comp` | FORMANT COMP | - | 0.0 | 1.0 | 1.0 | Toggle |
| 9 `global_pitch` | GLOBAL PITCH | st | -12.0 | 12.0 | 0.0 | Linear |
| 10 `global_formant` | GLOBAL FORMANT | st | -12.0 | 12.0 | 0.0 | Linear |
| 11 `spread` | SPREAD | % | 0.0 | 100.0 | 100.0 | Linear |
| 12 `source_level` | SOURCE | dB | -60.0 | 6.0 | 0.0 | Linear |
| 13 `harmony_level` | HARMONY | dB | -60.0 | 6.0 | 0.0 | Linear |
| 14 `output` | OUTPUT | dB | -12.0 | 12.0 | 0.0 | Linear |
| 15 `correction` | SOURCE CORRECTION | - | 0.0 | 3.0 | 0.0 | Choice |
| 16 `lfo1_rate` | LFO 1 RATE | Hz | 0.05 | 10.0 | 0.3 | Log |
| 17 `lfo2_rate` | LFO 2 RATE | Hz | 0.05 | 10.0 | 1.0 | Log |
| 18 `lfo3_rate` | LFO 3 RATE | Hz | 0.05 | 10.0 | 5.0 | Log |
| 19 `lfo4_rate` | LFO 4 RATE | Hz | 0.05 | 10.0 | 0.1 | Log |
| 20 `env_attack` | ENV ATTACK | ms | 1.0 | 500.0 | 10.0 | Log |
| 21 `env_release` | ENV RELEASE | ms | 10.0 | 2000.0 | 200.0 | Log |
| 22 `bypass` | MASTER BYPASS | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| SOURCE | dBFS | -60.0 | 0.0 |
| HARMONY | dBFS | -60.0 | 0.0 |
| OUTPUT | dBFS | -60.0 | 0.0 |
| SUNG NOTE | Hz | 0.0 | 1000.0 |
| VOICES ON | - | 0.0 | 8.0 |

**Producer sweet-spot starting numbers**

| Context | KEY | SCALE | HARMONY MODE | CHORD |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 | 1.0 | 0.0 | 0.0 |
| 808/Bass | 0.0 | 1.0 | 0.0 | 0.0 |
| Acoustic | 0.0 | 1.0 | 0.0 | 0.0 |
| Master | 0.0 | 1.0 | 0.0 | 0.0 |

### ConsoleCore

- ParamID count: **46**, Meters: **3**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `line_gain` | LINE GAIN | dB | -20.0 | 20.0 | 0.0 | Linear |
| 1 `mic_gain` | MIC GAIN | dB | 0.0 | 60.0 | 0.0 | Linear |
| 2 `analog_thd` | ANALOG THD | % | 0.0 | 100.0 | 0.0 | Linear |
| 3 `pad` | PAD -20 dB | - | 0.0 | 1.0 | 0.0 | Toggle |
| 4 `polarity` | POLARITY | - | 0.0 | 1.0 | 0.0 | Toggle |
| 5 `hp_freq` | HP FREQ | Hz | 20.0 | 350.0 | 20.0 | Log |
| 6 `lp_freq` | LP FREQ | Hz | 3000.0 | 20000.0 | 20000.0 | Log |
| 7 `filter_split` | FILTER SPLIT | - | 0.0 | 1.0 | 1.0 | Toggle |
| 8 `comp_threshold` | COMP THRESHOLD | dB | -30.0 | 10.0 | 0.0 | Linear |
| 9 `comp_ratio` | COMP RATIO | :1 | 1.0 | 20.0 | 1.0 | Log |
| 10 `comp_fast` | COMP FAST ATTACK | - | 0.0 | 1.0 | 0.0 | Toggle |
| 11 `comp_release` | COMP RELEASE | s | 0.1 | 4.0 | 0.3 | Log |
| 12 `gate_mode` | GATE / EXPAND | - | 0.0 | 1.0 | 0.0 | Choice |
| 13 `gate_threshold` | GATE THRESHOLD | dB | -80.0 | 0.0 | -60.0 | Linear |
| 14 `gate_range` | GATE RANGE | dB | 0.0 | 60.0 | 0.0 | Linear |
| 15 `gate_fast` | GATE FAST ATTACK | - | 0.0 | 1.0 | 0.0 | Toggle |
| 16 `gate_release` | GATE RELEASE | s | 0.05 | 4.0 | 0.25 | Log |
| 17 `dyn_enable` | DYNAMICS ENABLE | - | 0.0 | 1.0 | 1.0 | Toggle |
| 18 `post_eq` | POST EQ | - | 0.0 | 1.0 | 0.0 | Toggle |
| 19 `ext_sc` | EXT SC | - | 0.0 | 1.0 | 0.0 | Choice |
| 20 `routing` | ROUTING | - | 0.0 | 2.0 | 1.0 | Choice |
| 21 `lf_freq` | LF FREQ | Hz | 20.0 | 600.0 | 100.0 | Log |
| 22 `lf_gain` | LF GAIN | dB | -20.0 | 20.0 | 0.0 | Linear |
| 23 `lf_shape` | LF SHELF / BELL | - | 0.0 | 1.0 | 0.0 | Choice |
| 24 `lmf_freq` | LMF FREQ | Hz | 150.0 | 3000.0 | 600.0 | Log |
| 25 `lmf_gain` | LMF GAIN | dB | -20.0 | 20.0 | 0.0 | Linear |
| 26 `lmf_q` | LMF Q | - | 0.3 | 3.0 | 1.0 | Log |
| 27 `hmf_freq` | HMF FREQ | Hz | 500.0 | 8000.0 | 2500.0 | Log |
| 28 `hmf_gain` | HMF GAIN | dB | -20.0 | 20.0 | 0.0 | Linear |
| 29 `hmf_q` | HMF Q | - | 0.3 | 3.0 | 1.0 | Log |
| 30 `hf_freq` | HF FREQ | Hz | 1200.0 | 20000.0 | 8000.0 | Log |
| 31 `hf_gain` | HF GAIN | dB | -20.0 | 20.0 | 0.0 | Linear |
| 32 `hf_shape` | HF SHELF / BELL | - | 0.0 | 1.0 | 0.0 | Choice |
| 33 `eq_character` | EQ CHARACTER | - | 0.0 | 1.0 | 0.0 | Choice |
| 34 `eq_solo` | EQ SOLO | - | 0.0 | 1.0 | 0.0 | Toggle |
| 35 `eq_enable` | EQ ENABLE | - | 0.0 | 1.0 | 1.0 | Toggle |
| 36 `eq_to_sc` | EQ TO SC | - | 0.0 | 1.0 | 0.0 | Toggle |
| 37 `output` | OUTPUT | dB | -40.0 | 12.0 | 0.0 | Linear |
| 38 `width` | WIDTH | % | 0.0 | 200.0 | 100.0 | Linear |
| 39 `reverse` | REVERSE | - | 0.0 | 1.0 | 0.0 | Toggle |
| 40 `max_width` | MAX WIDTH (MW) | - | 0.0 | 1.0 | 0.0 | Toggle |
| 41 `protect_lows` | PROTECT LOWS | Hz | 20.0 | 500.0 | 20.0 | Log |
| 42 `vu_source` | VU SOURCE | - | 0.0 | 1.0 | 0.0 | Choice |
| 43 `clip_reset` | CLIP RESET | - | 0.0 | 1.0 | 0.0 | Toggle |
| 44 `family` | FAMILY MODE | - | 0.0 | 1.0 | 0.0 | Choice |
| 45 `bypass` | MASTER BYPASS | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| COMP GR | dB | -30.0 | 0.0 |
| GATE GR | dB | -60.0 | 0.0 |
| CLIP | - | 0.0 | 1.0 |

**Producer sweet-spot starting numbers**

| Context | LINE GAIN | MIC GAIN | ANALOG THD | PAD -20 dB |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 dB | 0.0 dB | 0.0 % | 0.0 |
| 808/Bass | 0.0 dB | 0.0 dB | 0.0 % | 0.0 |
| Acoustic | 0.0 dB | 0.0 dB | 0.0 % | 0.0 |
| Master | 0.0 dB | 0.0 dB | 0.0 % | 0.0 |

### DeEsser

- ParamID count: **8**, Meters: **3**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `thresh` | THRESH | dB | -48.0 | 0.0 | 0.0 | Linear |
| 1 `range` | RANGE | dB | 0.0 | 24.0 | 0.0 | Linear |
| 2 `freq` | FREQ | Hz | 2000.0 | 12000.0 | 6500.0 | Log |
| 3 `mode` | MODE | - | 0.0 | 1.0 | 0.0 | Choice |
| 4 `listen` | LISTEN | - | 0.0 | 1.0 | 0.0 | Toggle |
| 5 `attack` | ATTACK | ms | 0.1 | 10.0 | 1.0 | Log |
| 6 `release` | RELEASE | ms | 10.0 | 200.0 | 50.0 | Log |
| 7 `bypass` | MASTER BYPASS | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| IN | dB | -60.0 | 6.0 |
| OUT | dB | -60.0 | 6.0 |
| GAIN REDUCTION | dB | -24.0 | 0.0 |

**Producer sweet-spot starting numbers**

| Context | THRESH | RANGE | FREQ | MODE |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | -18 dB | 0.0 dB | 120 Hz / 3 kHz / 10 kHz | 0.0 |
| 808/Bass | -14 dB | 0.0 dB | 40 Hz / 80 Hz / 2 kHz | 0.0 |
| Acoustic | -22 dB | 0.0 dB | 80 Hz / 1.2 kHz / 8 kHz | 0.0 |
| Master | -9 dB | 0.0 dB | 60 Hz / 300 Hz / 8 kHz | 0.0 |

### DepthMatrix

- ParamID count: **12**, Meters: **10**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `trigger_enable` | TRIGGER ECHO ENABLE | - | 0.0 | 1.0 | 0.0 | Toggle |
| 1 `trigger_mode` | TRIGGER MODE | - | 0.0 | 1.0 | 0.0 | Choice |
| 2 `trigger` | TRIGGER | - | 0.0 | 1.0 | 0.0 | Toggle |
| 3 `slap_vso` | SLAPBACK VSO | - | 0.0 | 2.0 | 1.0 | Choice |
| 4 `ensemble_width` | ENSEMBLE WIDTH | - | 0.0 | 1.0 | 0.0 | Choice |
| 5 `ensemble_amount` | ENSEMBLE AMOUNT | % | 0.0 | 100.0 | 0.0 | Linear |
| 6 `huge_decay` | HUGE DECAY | % | 0.0 | 100.0 | 0.0 | Linear |
| 7 `input` | INPUT | dB | -24.0 | 12.0 | 0.0 | Linear |
| 8 `output` | OUTPUT | dB | -24.0 | 12.0 | 0.0 | Linear |
| 9 `mix` | WET / DRY | % | 0.0 | 100.0 | 0.0 | Linear |
| 10 `lock_mix` | LOCK MIX | - | 0.0 | 1.0 | 0.0 | Toggle |
| 11 `bypass` | MASTER BYPASS | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| INPUT | dBFS | -60.0 | 0.0 |
| OUTPUT | dBFS | -60.0 | 0.0 |
| DUAL ECHO | dBFS | -60.0 | 0.0 |
| TRIGGER ECHO | dBFS | -60.0 | 0.0 |
| SLAPBACK | dBFS | -60.0 | 0.0 |
| ENSEMBLE | dBFS | -60.0 | 0.0 |
| PLATE | dBFS | -60.0 | 0.0 |
| ROOM | dBFS | -60.0 | 0.0 |
| HALL | dBFS | -60.0 | 0.0 |
| HUGE | dBFS | -60.0 | 0.0 |

**Producer sweet-spot starting numbers**

| Context | TRIGGER ECHO ENABLE | TRIGGER MODE | TRIGGER | SLAPBACK VSO |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 | 0.0 | 0.0 | 1.0 |
| 808/Bass | 0.0 | 0.0 | 0.0 | 1.0 |
| Acoustic | 0.0 | 0.0 | 0.0 | 1.0 |
| Master | 0.0 | 0.0 | 0.0 | 1.0 |

### DrumKey

- ParamID count: **12**, Meters: **6**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `threshold` | THRESHOLD | dBFS | -70.0 | 0.0 | 0.0 | Linear |
| 1 `formant_shift` | FORMANT SHIFT | cents | -1200.0 | 1200.0 | 0.0 | Linear |
| 2 `speed` | SPEED | ms | 15.0 | 50.0 | 25.0 | Linear |
| 3 `processed_trim` | PROCESSED TRIM | dB | -6.0 | 6.0 | 0.0 | Linear |
| 4 `full_output` | FULL OUTPUT | dB | -24.0 | 12.0 | 0.0 | Linear |
| 5 `focus_low` | FOCUS LOW | Hz | 98.0 | 988.0 | 150.0 | Log |
| 6 `focus_high` | FOCUS HIGH | Hz | 98.0 | 988.0 | 500.0 | Log |
| 7 `monitor` | MONITOR | - | 0.0 | 1.0 | 0.0 | Toggle |
| 8 `mode` | MODE | - | 0.0 | 1.0 | 0.0 | Choice |
| 9 `input_clip_reset` | INPUT CLIP RESET | - | 0.0 | 1.0 | 0.0 | Toggle |
| 10 `output_clip_reset` | OUTPUT CLIP RESET | - | 0.0 | 1.0 | 0.0 | Toggle |
| 11 `bypass` | MASTER BYPASS | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| INPUT | dBFS | -60.0 | 0.0 |
| INPUT CLIP | - | 0.0 | 1.0 |
| OUTPUT | dBFS | -60.0 | 0.0 |
| OUTPUT CLIP | - | 0.0 | 1.0 |
| DETECTION | - | 0.0 | 1.0 |
| FOCUS | Hz | 98.0 | 988.0 |

**Producer sweet-spot starting numbers**

| Context | THRESHOLD | FORMANT SHIFT | SPEED | PROCESSED TRIM |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 dBFS | 0.0 cents | 25.0 ms | 0.0 dB |
| 808/Bass | 0.0 dBFS | 0.0 cents | 25.0 ms | 0.0 dB |
| Acoustic | 0.0 dBFS | 0.0 cents | 25.0 ms | 0.0 dB |
| Master | 0.0 dBFS | 0.0 cents | 25.0 ms | 0.0 dB |

### DynamicEq8

- ParamID count: **3**, Meters: **2**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `select` | SELECTED BAND | - | 0.0 | 7.0 | 0.0 | Choice |
| 1 `output` | OUTPUT | dB | -18.0 | 18.0 | 0.0 | Linear |
| 2 `bypass` | BYPASS | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| INPUT | dB | -60.0 | 0.0 |
| OUTPUT | dB | -60.0 | 0.0 |

**Producer sweet-spot starting numbers**

| Context | SELECTED BAND | OUTPUT | BYPASS |
|:--------|:-----|:-----|:-----|
| Vocals | 0.0 | 0.0 dB | 0.0 |
| 808/Bass | 0.0 | 0.0 dB | 0.0 |
| Acoustic | 0.0 | 0.0 dB | 0.0 |
| Master | 0.0 | -0.3 dB | 0.0 |

### EchoForge

- ParamID count: **23**, Meters: **5**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `time_l` | LEFT DELAY | ms | 1.0 | 5000.0 | 250.0 | Log |
| 1 `time_r` | RIGHT DELAY | ms | 1.0 | 5000.0 | 375.0 | Log |
| 2 `sync_mode` | SYNC MODE | - | 0.0 | 2.0 | 2.0 | Choice |
| 3 `bpm` | BPM | - | 40.0 | 300.0 | 120.0 | Linear |
| 4 `tap` | TAP | - | 0.0 | 1.0 | 0.0 | Toggle |
| 5 `dual_link` | DUAL LINK | - | 0.0 | 1.0 | 0.0 | Toggle |
| 6 `ping_pong` | PING PONG | - | 0.0 | 1.0 | 1.0 | Toggle |
| 7 `direction` | DIRECTION | - | 0.0 | 1.0 | 0.0 | Choice |
| 8 `polarity_l` | POLARITY L | - | 0.0 | 1.0 | 0.0 | Toggle |
| 9 `polarity_r` | POLARITY R | - | 0.0 | 1.0 | 0.0 | Toggle |
| 10 `feedback` | FEEDBACK | % | 0.0 | 200.0 | 0.0 | Linear |
| 11 `mod_depth` | MODULATION DEPTH | % | 0.0 | 100.0 | 0.0 | Linear |
| 12 `mod_rate` | MODULATION RATE | Hz | 0.1 | 6000.0 | 0.5 | Log |
| 13 `high_pass` | HIGH PASS | Hz | 20.0 | 2000.0 | 20.0 | Log |
| 14 `low_pass` | LOW PASS | Hz | 500.0 | 20000.0 | 20000.0 | Log |
| 15 `filter_link` | FILTER LINK | - | 0.0 | 1.0 | 0.0 | Toggle |
| 16 `filter_off` | FILTER OFF | - | 0.0 | 1.0 | 0.0 | Toggle |
| 17 `character` | CHARACTER | - | 0.0 | 4.0 | 0.0 | Choice |
| 18 `lofi` | LOFI | - | 0.0 | 1.0 | 0.0 | Toggle |
| 19 `mix` | WET / DRY | % | 0.0 | 100.0 | 0.0 | Linear |
| 20 `output` | OUTPUT | dB | -18.0 | 18.0 | 0.0 | Linear |
| 21 `peak_reset` | PEAK RESET | - | 0.0 | 1.0 | 0.0 | Toggle |
| 22 `bypass` | MASTER BYPASS | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| OUTPUT L | dB | -36.0 | 0.0 |
| OUTPUT R | dB | -36.0 | 0.0 |
| PEAK L | dB | -36.0 | 0.0 |
| PEAK R | dB | -36.0 | 0.0 |
| TEMPO | bpm | 40.0 | 300.0 |

**Producer sweet-spot starting numbers**

| Context | LEFT DELAY | RIGHT DELAY | SYNC MODE | BPM |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 250.0 ms | 375.0 ms | 2.0 | 120.0 |
| 808/Bass | 250.0 ms | 375.0 ms | 2.0 | 120.0 |
| Acoustic | 250.0 ms | 375.0 ms | 2.0 | 120.0 |
| Master | 250.0 ms | 375.0 ms | 2.0 | 120.0 |

### EmberStrip

- ParamID count: **18**, Meters: **3**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `polarity` | POLARITY | - | 0.0 | 1.0 | 0.0 | Toggle |
| 1 `hp` | HP | - | 0.0 | 2.0 | 0.0 | Choice |
| 2 `sensitivity` | SENSITIVITY | dB | -12.0 | 12.0 | 0.0 | Linear |
| 3 `drive` | DRIVE | - | 0.0 | 100.0 | 0.0 | Linear |
| 4 `bass_on` | BASS SHELF ON | - | 0.0 | 1.0 | 1.0 | Toggle |
| 5 `bass` | BASS SHELF | dB | -15.0 | 15.0 | 0.0 | Linear |
| 6 `mid_freq` | MID FREQ | Hz | 100.0 | 5000.0 | 1000.0 | Log |
| 7 `mid_gain` | MID GAIN | dB | -12.0 | 12.0 | 0.0 | Linear |
| 8 `high_on` | HIGH SHELF ON | - | 0.0 | 1.0 | 1.0 | Toggle |
| 9 `high` | HIGH SHELF | dB | -15.0 | 15.0 | 0.0 | Linear |
| 10 `expand` | EXPAND | - | 0.0 | 100.0 | 0.0 | Linear |
| 11 `expand_mode` | GATE / EXPAND | - | 0.0 | 1.0 | 1.0 | Choice |
| 12 `compress` | COMPRESS | - | 0.0 | 100.0 | 0.0 | Linear |
| 13 `aggressive` | AGGRESSIVE | - | 0.0 | 1.0 | 0.0 | Toggle |
| 14 `calibration` | CALIBRATION | dB | -12.0 | 12.0 | 0.0 | Linear |
| 15 `clip_reset` | CLIP RESET | - | 0.0 | 1.0 | 0.0 | Toggle |
| 16 `bypass` | MASTER BYPASS | - | 0.0 | 1.0 | 0.0 | Toggle |
| 17 `output` | OUTPUT | dB | -48.0 | 12.0 | 0.0 | Linear |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| EXPANSION ACTIVITY | dB | -40.0 | 0.0 |
| COMPRESSION ACTIVITY | dB | -30.0 | 0.0 |
| CLIP | - | 0.0 | 1.0 |

**Producer sweet-spot starting numbers**

| Context | POLARITY | HP | SENSITIVITY | DRIVE |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 | 0.0 | 0.0 dB | 0.0 |
| 808/Bass | 0.0 | 0.0 | 0.0 dB | 0.0 |
| Acoustic | 0.0 | 0.0 | 0.0 dB | 0.0 |
| Master | 0.0 | 0.0 | 0.0 dB | 0.0 |

### GlowLevel

- ParamID count: **11**, Meters: **3**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `gain` | GAIN | - | 0.0 | 100.0 | 0.0 | Linear |
| 1 `compression` | COMPRESSION | - | 0.0 | 100.0 | 0.0 | Linear |
| 2 `mode` | MODE | - | 0.0 | 1.0 | 0.0 | Choice |
| 3 `auto_makeup` | AUTO MAKEUP | - | 0.0 | 1.0 | 0.0 | Toggle |
| 4 `hi_freq` | HI FREQ DETECTOR EMPHASIS | - | 0.0 | 100.0 | 100.0 | Linear |
| 5 `mix` | MIX | % | 0.0 | 100.0 | 0.0 | Linear |
| 6 `trim` | POST-MIX TRIM | dB | -18.0 | 18.0 | 0.0 | Linear |
| 7 `analog_noise` | ANALOG NOISE | - | 0.0 | 2.0 | 0.0 | Choice |
| 8 `meter` | METER | - | 0.0 | 2.0 | 0.0 | Choice |
| 9 `clip_reset` | CLIP RESET | - | 0.0 | 1.0 | 0.0 | Toggle |
| 10 `bypass` | MASTER BYPASS | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| GAIN REDUCTION | dB | -30.0 | 0.0 |
| CLIP | - | 0.0 | 1.0 |
| OUTPUT | dBFS | -60.0 | 0.0 |

**Producer sweet-spot starting numbers**

| Context | GAIN | COMPRESSION | MODE | AUTO MAKEUP |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 | 0.0 | 0.0 | 0.0 |
| 808/Bass | 0.0 | 0.0 | 0.0 | 0.0 |
| Acoustic | 0.0 | 0.0 | 0.0 | 0.0 |
| Master | 0.0 | 0.0 | 0.0 | 0.0 |

### GraphicForge

- ParamID count: **14**, Meters: **3**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `g31` | 31 HZ | dB | -12.0 | 12.0 | 0.0 | Linear |
| 1 `g63` | 63 HZ | dB | -12.0 | 12.0 | 0.0 | Linear |
| 2 `g125` | 125 HZ | dB | -12.0 | 12.0 | 0.0 | Linear |
| 3 `g250` | 250 HZ | dB | -12.0 | 12.0 | 0.0 | Linear |
| 4 `g500` | 500 HZ | dB | -12.0 | 12.0 | 0.0 | Linear |
| 5 `g1k` | 1 KHZ | dB | -12.0 | 12.0 | 0.0 | Linear |
| 6 `g2k` | 2 KHZ | dB | -12.0 | 12.0 | 0.0 | Linear |
| 7 `g4k` | 4 KHZ | dB | -12.0 | 12.0 | 0.0 | Linear |
| 8 `g8k` | 8 KHZ | dB | -12.0 | 12.0 | 0.0 | Linear |
| 9 `g16k` | 16 KHZ | dB | -12.0 | 12.0 | 0.0 | Linear |
| 10 `eq_in` | EQ | - | 0.0 | 1.0 | 1.0 | Toggle |
| 11 `analog` | ANALOG | - | 0.0 | 1.0 | 0.0 | Toggle |
| 12 `polarity` | POLARITY | - | 0.0 | 1.0 | 0.0 | Toggle |
| 13 `output` | OUTPUT | dB | -18.0 | 18.0 | 0.0 | Linear |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| LEFT | dBFS | -60.0 | 0.0 |
| RIGHT | dBFS | -60.0 | 0.0 |
| PEAK | dBFS | -60.0 | 0.0 |

**Producer sweet-spot starting numbers**

| Context | 31 HZ | 63 HZ | 125 HZ | 250 HZ |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 dB | 0.0 dB | 0.0 dB | 0.0 dB |
| 808/Bass | 0.0 dB | 0.0 dB | 0.0 dB | 0.0 dB |
| Acoustic | 0.0 dB | 0.0 dB | 0.0 dB | 0.0 dB |
| Master | 0.0 dB | 0.0 dB | 0.0 dB | 0.0 dB |

### HemReverb

- ParamID count: **15**, Meters: **2**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `pre_delay` | PRE-DELAY | ms | 0.0 | 200.0 | 0.0 | Linear |
| 1 `size` | SIZE | - | 0.5 | 10.0 | 1.0 | Log |
| 2 `decay` | DECAY | s | 0.2 | 10.0 | 2.0 | Log |
| 3 `damping` | DAMPING | Hz | 1000.0 | 20000.0 | 8000.0 | Log |
| 4 `diffusion` | DIFFUSION | % | 0.0 | 100.0 | 0.0 | Linear |
| 5 `early_reflections` | EARLY REFLECTIONS | % | 0.0 | 100.0 | 0.0 | Linear |
| 6 `modulation` | MODULATION | Hz | 0.0 | 2.0 | 0.0 | Linear |
| 7 `mix` | MIX | % | 0.0 | 100.0 | 0.0 | Linear |
| 8 `output` | OUTPUT | dB | -24.0 | 24.0 | 0.0 | Linear |
| 9 `algorithm` | ALGORITHM | - | 0.0 | 4.0 | 0.0 | Choice |
| 10 `low_cut` | LOW CUT | Hz | 20.0 | 1000.0 | 20.0 | Log |
| 11 `high_cut` | HIGH CUT | Hz | 4000.0 | 20000.0 | 20000.0 | Log |
| 12 `width` | WIDTH | % | 0.0 | 100.0 | 100.0 | Linear |
| 13 `freeze` | FREEZE | - | 0.0 | 1.0 | 0.0 | Toggle |
| 14 `bypass` | BYPASS | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| IN | dB | -60.0 | 0.0 |
| OUT | dB | -60.0 | 0.0 |

**Producer sweet-spot starting numbers**

| Context | PRE-DELAY | SIZE | DECAY | DAMPING |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 ms | 1.0 | 2.0 s | 8000.0 Hz |
| 808/Bass | 0.0 ms | 1.0 | 2.0 s | 8000.0 Hz |
| Acoustic | 0.0 ms | 1.0 | 2.0 s | 8000.0 Hz |
| Master | 0.0 ms | 1.0 | 2.0 s | 8000.0 Hz |

### HitContour

- ParamID count: **12**, Meters: **3**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `attack_amount` | ATTACK AMOUNT | - | -100.0 | 100.0 | 0.0 | Linear |
| 1 `attack_sensitivity` | ATTACK SENSITIVITY | - | 0.0 | 100.0 | 0.0 | Linear |
| 2 `attack_shape` | ATTACK SHAPE | - | 0.0 | 2.0 | 0.0 | Choice |
| 3 `attack_duration` | ATTACK DURATION | ms | 0.5 | 500.0 | 20.0 | Log |
| 4 `sustain_amount` | SUSTAIN AMOUNT | - | -100.0 | 100.0 | 0.0 | Linear |
| 5 `sustain_sensitivity` | SUSTAIN SENSITIVITY | - | 0.0 | 100.0 | 0.0 | Linear |
| 6 `sustain_shape` | SUSTAIN SHAPE | - | 0.0 | 2.0 | 0.0 | Choice |
| 7 `sustain_duration` | SUSTAIN DURATION | ms | 30.0 | 1000.0 | 200.0 | Log |
| 8 `mix` | MIX | % | 0.0 | 100.0 | 0.0 | Linear |
| 9 `output` | OUTPUT | dB | -24.0 | 24.0 | 0.0 | Linear |
| 10 `guard` | GUARD | - | 0.0 | 2.0 | 0.0 | Choice |
| 11 `bypass` | MASTER BYPASS | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| GAIN CHANGE | dB | -24.0 | 24.0 |
| GUARD REDUCTION | dB | -24.0 | 0.0 |
| OUTPUT | dBFS | -60.0 | 0.0 |

**Producer sweet-spot starting numbers**

| Context | ATTACK AMOUNT | ATTACK SENSITIVITY | ATTACK SHAPE | ATTACK DURATION |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 | 0.0 | 0.0 | 8 ms |
| 808/Bass | 0.0 | 0.0 | 0.0 | 25 ms |
| Acoustic | 0.0 | 0.0 | 0.0 | 15 ms |
| Master | 0.0 | 0.0 | 0.0 | 30 ms |

### ImpactCrown

- ParamID count: **18**, Meters: **3**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `input_gain` | INPUT GAIN | dB | -24.0 | 24.0 | 0.0 | Linear |
| 1 `low_enable` | LOW ENABLE | - | 0.0 | 1.0 | 1.0 | Toggle |
| 2 `low` | LOW | - | 0.0 | 100.0 | 0.0 | Linear |
| 3 `note` | NOTE | - | 0.0 | 24.0 | 7.0 | Choice |
| 4 `body_enable` | BODY ENABLE | - | 0.0 | 1.0 | 1.0 | Toggle |
| 5 `body` | BODY | - | 0.0 | 100.0 | 0.0 | Linear |
| 6 `enhance_enable` | ENHANCE ENABLE | - | 0.0 | 1.0 | 1.0 | Toggle |
| 7 `enhance` | ENHANCE | - | 0.0 | 100.0 | 0.0 | Linear |
| 8 `focus` | FOCUS | - | 0.0 | 100.0 | 0.0 | Linear |
| 9 `dynamic_punch` | DYNAMIC PUNCH | - | 0.0 | 100.0 | 0.0 | Linear |
| 10 `stereo_image` | STEREO IMAGE | - | 0.0 | 100.0 | 0.0 | Linear |
| 11 `high_enable` | HIGH ENABLE | - | 0.0 | 1.0 | 1.0 | Toggle |
| 12 `high` | HIGH | - | 0.0 | 100.0 | 0.0 | Linear |
| 13 `drive_gain` | DRIVE GAIN | dB | 0.0 | 24.0 | 0.0 | Linear |
| 14 `clip_limit` | CLIP / LIMIT | - | 0.0 | 1.0 | 0.0 | Choice |
| 15 `output_attenuation` | OUTPUT ATTENUATION | dB | -24.0 | 0.0 | 0.0 | Linear |
| 16 `peak_reset` | OUTPUT PEAK RESET | - | 0.0 | 1.0 | 0.0 | Toggle |
| 17 `bypass` | MASTER BYPASS | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| INPUT | dBFS | -60.0 | 0.0 |
| SENSITIVITY | - | 0.0 | 2.0 |
| OUTPUT PEAK | dBFS | -60.0 | 6.0 |

**Producer sweet-spot starting numbers**

| Context | INPUT GAIN | LOW ENABLE | LOW | NOTE |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 dB | 1.0 | 0.0 | 7.0 |
| 808/Bass | 0.0 dB | 1.0 | 0.0 | 7.0 |
| Acoustic | 0.0 dB | 1.0 | 0.0 | 7.0 |
| Master | 0.0 dB | 1.0 | 0.0 | 7.0 |

### ImpactGuide

- ParamID count: **12**, Meters: **8**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `threshold` | THRESHOLD | dB | -36.0 | 0.0 | 0.0 | Linear |
| 1 `focus_freq` | FOCUS FREQUENCY | Hz | 20.0 | 20000.0 | 1000.0 | Log |
| 2 `focus_gain` | FOCUS GAIN | dB | -12.0 | 12.0 | 0.0 | Linear |
| 3 `focus_shape` | FOCUS SHAPE | - | 0.0 | 2.0 | 0.0 | Choice |
| 4 `tilt` | TILT DARK / BRIGHT | dB | -6.0 | 6.0 | 0.0 | Linear |
| 5 `speed` | SPEED | - | 0.0 | 1.0 | 0.0 | Choice |
| 6 `knee` | KNEE | - | 0.0 | 1.0 | 1.0 | Choice |
| 7 `mix` | WET / DRY | % | 0.0 | 100.0 | 0.0 | Linear |
| 8 `output` | OUTPUT GAIN | dB | -24.0 | 24.0 | 0.0 | Linear |
| 9 `auto_gain` | AUTO GAIN | - | 0.0 | 1.0 | 0.0 | Toggle |
| 10 `level_match` | LEVEL MATCH | - | 0.0 | 1.0 | 0.0 | Toggle |
| 11 `mode` | MODE | - | 0.0 | 1.0 | 0.0 | Choice |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| INPUT CLIP | - | 0.0 | 1.0 |
| OUTPUT CLIP | - | 0.0 | 1.0 |
| GAIN REDUCTION | dB | -24.0 | 0.0 |
| LEVEL MATCH | dB | -24.0 | 24.0 |
| GR LOW | dB | -24.0 | 0.0 |
| GR LOW MID | dB | -24.0 | 0.0 |
| GR HIGH MID | dB | -24.0 | 0.0 |
| GR HIGH | dB | -24.0 | 0.0 |

**Producer sweet-spot starting numbers**

| Context | THRESHOLD | FOCUS FREQUENCY | FOCUS GAIN | FOCUS SHAPE |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | -18 dB | 120 Hz / 3 kHz / 10 kHz | 0.0 dB | 0.0 |
| 808/Bass | -14 dB | 40 Hz / 80 Hz / 2 kHz | 0.0 dB | 0.0 |
| Acoustic | -22 dB | 80 Hz / 1.2 kHz / 8 kHz | 0.0 dB | 0.0 |
| Master | -9 dB | 60 Hz / 300 Hz / 8 kHz | 0.0 dB | 0.0 |

### LeadSuite

- ParamID count: **6**, Meters: **5**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `input` | INPUT SENSITIVITY | dB | -10.0 | 10.0 | 0.0 | Linear |
| 1 `output` | OUTPUT | dB | -10.0 | 10.0 | 0.0 | Linear |
| 2 `balance` | BALANCE | dB | -6.0 | 6.0 | 0.0 | Linear |
| 3 `stereo` | STEREO MODE | - | 0.0 | 1.0 | 1.0 | Choice |
| 4 `tempo_sync` | TEMPO SYNC | - | 0.0 | 1.0 | 1.0 | Toggle |
| 5 `bypass` | MASTER BYPASS | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| INPUT L | dB | -20.0 | 6.0 |
| INPUT R | dB | -20.0 | 6.0 |
| OUTPUT L | dB | -20.0 | 6.0 |
| OUTPUT R | dB | -20.0 | 6.0 |
| COMPRESSION | dB | -20.0 | 0.0 |

**Producer sweet-spot starting numbers**

| Context | INPUT SENSITIVITY | OUTPUT | BALANCE | STEREO MODE |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 dB | 0.0 dB | 0.0 dB | 1.0 |
| 808/Bass | 0.0 dB | 0.0 dB | 0.0 dB | 1.0 |
| Acoustic | 0.0 dB | 0.0 dB | 0.0 dB | 1.0 |
| Master | 0.0 dB | -0.3 dB | 0.0 dB | 1.0 |

### LevelPilot

- ParamID count: **14**, Meters: **4**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `target` | TARGET | dBFS | -42.0 | 0.0 | -21.0 | Linear |
| 1 `max_gain` | MAX GAIN | dB | 0.0 | 12.0 | 6.0 | Linear |
| 2 `min_gain` | MIN GAIN | dB | -12.0 | 0.0 | -6.0 | Linear |
| 3 `span` | SPAN | dB | 0.0 | 24.0 | 0.0 | Linear |
| 4 `motor` | MOTOR RIDE | - | 0.0 | 100.0 | 50.0 | Linear |
| 5 `idle_gain` | IDLE GAIN | dB | -12.0 | 12.0 | 0.0 | Linear |
| 6 `sidechain` | SIDECHAIN | - | 0.0 | 1.0 | 0.0 | Toggle |
| 7 `music_influence` | MUSIC INFLUENCE | - | 0.0 | 100.0 | 0.0 | Linear |
| 8 `bleed_guard` | BLEED GUARD | dBFS | -80.0 | -24.0 | -48.0 | Linear |
| 9 `low_latency` | LOW LATENCY | - | 0.0 | 1.0 | 0.0 | Toggle |
| 10 `automation` | AUTOMATION | - | 0.0 | 2.0 | 0.0 | Choice |
| 11 `ride_gain` | RIDE GAIN | dB | -12.0 | 12.0 | 0.0 | Linear |
| 12 `output_trim` | OUTPUT TRIM | dB | -12.0 | 12.0 | 0.0 | Linear |
| 13 `bypass` | BYPASS | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| VOICE | dBFS | -60.0 | 0.0 |
| MUSIC | dBFS | -60.0 | 0.0 |
| OUTPUT | dBFS | -60.0 | 0.0 |
| RIDING | - | 0.0 | 1.0 |

**Producer sweet-spot starting numbers**

| Context | TARGET | MAX GAIN | MIN GAIN | SPAN |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | -21.0 dBFS | 6.0 dB | -6.0 dB | 0.0 dB |
| 808/Bass | -21.0 dBFS | 6.0 dB | -6.0 dB | 0.0 dB |
| Acoustic | -21.0 dBFS | 6.0 dB | -6.0 dB | 0.0 dB |
| Master | -21.0 dBFS | 6.0 dB | -6.0 dB | 0.0 dB |

### MasterCouncil

- ParamID count: **25**, Meters: **7**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `input_enable` | INPUT ENABLE | - | 0.0 | 1.0 | 1.0 | Toggle |
| 1 `input_gain` | INPUT GAIN | dB | -18.0 | 18.0 | 0.0 | Linear |
| 2 `tape_eq` | TAPE EQ | - | 0.0 | 2.0 | 0.0 | Choice |
| 3 `speed` | SPEED | - | 0.0 | 1.0 | 1.0 | Choice |
| 4 `polarity` | L/R POLARITY | - | 0.0 | 3.0 | 0.0 | Choice |
| 5 `swap` | SWAP L<->R | - | 0.0 | 1.0 | 0.0 | Toggle |
| 6 `balance` | BALANCE | dB | -6.0 | 6.0 | 0.0 | Linear |
| 7 `phase` | PHASE | - | 0.0 | 2.0 | 0.0 | Choice |
| 8 `tone_enable` | TONE ENABLE | - | 0.0 | 1.0 | 1.0 | Toggle |
| 9 `tone_mode` | TONE STEREO / DUAL / M-S | - | 0.0 | 2.0 | 0.0 | Choice |
| 10 `tone_link` | TONE LINK | - | 0.0 | 1.0 | 1.0 | Toggle |
| 11 `dyn_enable` | DYNAMICS ENABLE | - | 0.0 | 1.0 | 1.0 | Toggle |
| 12 `dyn_mode` | DYNAMICS STEREO / DUAL / M-S | - | 0.0 | 2.0 | 0.0 | Choice |
| 13 `dyn_link` | DYNAMICS LINK | - | 0.0 | 1.0 | 1.0 | Toggle |
| 14 `filter_enable` | FILTER ENABLE | - | 0.0 | 1.0 | 1.0 | Toggle |
| 15 `filter_mode` | FILTER STEREO / DUAL / M-S | - | 0.0 | 2.0 | 0.0 | Choice |
| 16 `filter_link` | FILTER LINK | - | 0.0 | 1.0 | 1.0 | Toggle |
| 17 `output_enable` | OUTPUT ENABLE | - | 0.0 | 1.0 | 1.0 | Toggle |
| 18 `width` | WIDTH | % | 0.0 | 200.0 | 100.0 | Linear |
| 19 `monitor` | MONITOR | - | 0.0 | 5.0 | 1.0 | Choice |
| 20 `output_l` | OUTPUT L | dB | -18.0 | 12.0 | 0.0 | Linear |
| 21 `output_r` | OUTPUT R | dB | -18.0 | 12.0 | 0.0 | Linear |
| 22 `output_link` | OUTPUT LINK | - | 0.0 | 1.0 | 1.0 | Toggle |
| 23 `meter_type` | METER TYPE | - | 0.0 | 2.0 | 0.0 | Choice |
| 24 `bypass` | MASTER BYPASS | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| INPUT L | dBFS | -60.0 | 0.0 |
| INPUT R | dBFS | -60.0 | 0.0 |
| GR L | dB | -30.0 | 0.0 |
| GR R | dB | -30.0 | 0.0 |
| OUTPUT L | dBFS | -60.0 | 0.0 |
| OUTPUT R | dBFS | -60.0 | 0.0 |
| CORRELATION | - | -1.0 | 1.0 |

**Producer sweet-spot starting numbers**

| Context | INPUT ENABLE | INPUT GAIN | TAPE EQ | SPEED |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 1.0 | 0.0 dB | 0.0 | 1.0 |
| 808/Bass | 1.0 | 0.0 dB | 0.0 | 1.0 |
| Acoustic | 1.0 | 0.0 dB | 0.0 | 1.0 |
| Master | 1.0 | 0.0 dB | 0.0 | 1.0 |

### MasterLimiter

- ParamID count: **16**, Meters: **3**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `threshold` | THRESHOLD | dB | -40.0 | 0.0 | 0.0 | Linear |
| 1 `ceiling` | CEILING | dBFS | -4.0 | 0.0 | 0.0 | Linear |
| 2 `release` | RELEASE | ms | 1.0 | 2000.0 | 100.0 | Log |
| 3 `lookahead` | LOOKAHEAD | ms | 0.1 | 10.0 | 1.0 | Log |
| 4 `character` | CHARACTER | - | 0.0 | 4.0 | 0.0 | Choice |
| 5 `true_peak` | TRUE PEAK | - | 0.0 | 1.0 | 1.0 | Toggle |
| 6 `isp` | ISP | - | 0.0 | 1.0 | 1.0 | Toggle |
| 7 `input_gain` | INPUT GAIN | dB | -12.0 | 12.0 | 0.0 | Linear |
| 8 `output_gain` | OUTPUT GAIN | dB | -12.0 | 12.0 | 0.0 | Linear |
| 9 `dither` | DITHER | - | 0.0 | 1.0 | 0.0 | Toggle |
| 10 `bit_depth` | BIT DEPTH | - | 0.0 | 1.0 | 1.0 | Choice |
| 11 `limiter_mode` | LIMITER MODE | - | 0.0 | 2.0 | 0.0 | Choice |
| 12 `oversampling` | OVERSAMPLING | - | 0.0 | 3.0 | 2.0 | Choice |
| 13 `release_mode` | RELEASE MODE | - | 0.0 | 2.0 | 0.0 | Choice |
| 14 `link` | LINK | - | 0.0 | 2.0 | 0.0 | Choice |
| 15 `bypass` | MASTER BYPASS | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| IN | dB | -60.0 | 0.0 |
| OUT | dB | -60.0 | 0.0 |
| GAIN REDUCTION | dB | -20.0 | 0.0 |

**Producer sweet-spot starting numbers**

| Context | THRESHOLD | CEILING | RELEASE | LOOKAHEAD |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | -18 dB | 0.0 dBFS | 120 ms | 1.0 ms |
| 808/Bass | -14 dB | 0.0 dBFS | 180 ms | 1.0 ms |
| Acoustic | -22 dB | 0.0 dBFS | 150 ms | 1.0 ms |
| Master | -9 dB | 0.0 dBFS | 250 ms | 1.0 ms |

### MixBond

- ParamID count: **15**, Meters: **0**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `threshold` | THRESHOLD | dB | -15.0 | 15.0 | 0.0 | Linear |
| 1 `makeup` | MAKEUP | dB | -5.0 | 15.0 | 0.0 | Linear |
| 2 `attack` | ATTACK | - | 0.0 | 5.0 | 3.0 | Choice |
| 3 `release` | RELEASE | - | 0.0 | 4.0 | 4.0 | Choice |
| 4 `ratio` | RATIO | - | 0.0 | 2.0 | 1.0 | Choice |
| 5 `sc_hp_on` | SIDECHAIN HP | - | 0.0 | 1.0 | 0.0 | Choice |
| 6 `sc_hp_freq` | SIDECHAIN HP FREQ | Hz | 21.0 | 500.0 | 60.0 | Log |
| 7 `ext_sc` | EXTERNAL SC | - | 0.0 | 1.0 | 0.0 | Choice |
| 8 `fade_time` | FADE TIMER | s | 1.0 | 60.0 | 10.0 | Linear |
| 9 `fade` | FADE | - | 0.0 | 1.0 | 0.0 | Choice |
| 10 `mix` | MIX | % | 0.0 | 100.0 | 0.0 | Linear |
| 11 `trim` | OUTPUT TRIM | dB | -18.0 | 18.0 | 0.0 | Linear |
| 12 `analog` | ANALOG | - | 0.0 | 1.0 | 0.0 | Choice |
| 13 `comp_in` | COMP | - | 0.0 | 1.0 | 1.0 | Choice |
| 14 `bypass` | MASTER BYPASS | - | 0.0 | 1.0 | 0.0 | Toggle |

**Producer sweet-spot starting numbers**

| Context | THRESHOLD | MAKEUP | ATTACK | RELEASE |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | -18 dB | 0.0 dB | 3.0 | 4.0 |
| 808/Bass | -14 dB | 0.0 dB | 3.0 | 4.0 |
| Acoustic | -22 dB | 0.0 dB | 3.0 | 4.0 |
| Master | -9 dB | 0.0 dB | 3.0 | 4.0 |

### MonitorSphere

- ParamID count: **5**, Meters: **2**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `mode` | MODE | - | 0.0 | 5.0 | 0.0 | Choice |
| 1 `crossfeed` | CROSSFEED | % | 0.0 | 100.0 | 0.0 | Linear |
| 2 `room_amt` | ROOM AMOUNT | % | 0.0 | 100.0 | 0.0 | Linear |
| 3 `dim` | DIM | - | 0.0 | 1.0 | 0.0 | Choice |
| 4 `output` | OUTPUT | dB | -12.0 | 12.0 | 0.0 | Linear |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| OUT L | dB | -60.0 | 6.0 |
| OUT R | dB | -60.0 | 6.0 |

**Producer sweet-spot starting numbers**

| Context | MODE | CROSSFEED | ROOM AMOUNT | DIM |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 | 0.0 % | 0.0 % | 0.0 |
| 808/Bass | 0.0 | 0.0 % | 0.0 % | 0.0 |
| Acoustic | 0.0 | 0.0 % | 0.0 % | 0.0 |
| Master | 0.0 | 0.0 % | 0.0 % | 0.0 |

### MotionField

- ParamID count: **39**, Meters: **2**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `chorus_enable` | CHORUS ENABLE | - | 0.0 | 1.0 | 1.0 | Toggle |
| 1 `chorus_input` | CHORUS INPUT GAIN | dB | -24.0 | 12.0 | 0.0 | Linear |
| 2 `chorus_type` | CHORUS TYPE | - | 0.0 | 1.0 | 0.0 | Choice |
| 3 `intensity` | INTENSITY | % | 0.0 | 100.0 | 0.0 | Linear |
| 4 `chorus_width` | CHORUS WIDTH | % | 0.0 | 100.0 | 0.0 | Linear |
| 5 `to_delay` | TO DELAY | % | 0.0 | 100.0 | 0.0 | Linear |
| 6 `delay_enable` | DELAY ENABLE | - | 0.0 | 1.0 | 1.0 | Toggle |
| 7 `delay_input` | DELAY INPUT GAIN | dB | -24.0 | 12.0 | 0.0 | Linear |
| 8 `ping_pong` | PING PONG | - | 0.0 | 1.0 | 0.0 | Toggle |
| 9 `delay_sync` | DELAY SYNC | - | 0.0 | 1.0 | 0.0 | Toggle |
| 10 `delay_time` | DELAY TIME | ms | 1.0 | 2000.0 | 375.0 | Log |
| 11 `feedback` | FEEDBACK | % | 0.0 | 95.0 | 0.0 | Linear |
| 12 `delay_hp` | DELAY HP | Hz | 20.0 | 2000.0 | 20.0 | Log |
| 13 `delay_lp` | DELAY LP | Hz | 500.0 | 20000.0 | 20000.0 | Log |
| 14 `mod_depth` | MOD DEPTH | % | 0.0 | 100.0 | 0.0 | Linear |
| 15 `mod_rate` | MOD RATE | Hz | 0.05 | 10.0 | 0.5 | Log |
| 16 `lr_offset` | L/R OFFSET | ms | 0.0 | 100.0 | 0.0 | Linear |
| 17 `mod_offset` | MOD OFFSET | deg | 0.0 | 180.0 | 0.0 | Linear |
| 18 `to_reverb` | TO REVERB | % | 0.0 | 100.0 | 0.0 | Linear |
| 19 `reverb_enable` | REVERB ENABLE | - | 0.0 | 1.0 | 1.0 | Toggle |
| 20 `reverb_input` | REVERB INPUT GAIN | dB | -24.0 | 12.0 | 0.0 | Linear |
| 21 `space` | SPACE TYPE | - | 0.0 | 1.0 | 0.0 | Choice |
| 22 `decay` | DECAY | s | 0.2 | 20.0 | 3.0 | Log |
| 23 `reverb_hp` | REVERB HP | Hz | 20.0 | 2000.0 | 20.0 | Log |
| 24 `reverb_lp` | REVERB LP | Hz | 500.0 | 20000.0 | 20000.0 | Log |
| 25 `reverb_predelay` | PREDELAY | ms | 0.0 | 250.0 | 0.0 | Linear |
| 26 `damp` | DAMP | % | 0.0 | 100.0 | 0.0 | Linear |
| 27 `reverb_width` | REVERB WIDTH | % | 0.0 | 100.0 | 0.0 | Linear |
| 28 `morph_mode` | MORPH MODE | - | 0.0 | 1.0 | 0.0 | Choice |
| 29 `global_reverse` | GLOBAL REVERSE | - | 0.0 | 1.0 | 0.0 | Toggle |
| 30 `reset_param` | RESET PARAM | - | 0.0 | 1.0 | 0.0 | Toggle |
| 31 `morph` | A - B | % | 0.0 | 100.0 | 0.0 | Linear |
| 32 `auto` | AUTO | - | 0.0 | 1.0 | 0.0 | Toggle |
| 33 `sensitivity` | SENSITIVITY | % | 0.0 | 100.0 | 0.0 | Linear |
| 34 `attack` | ATTACK | ms | 1.0 | 500.0 | 20.0 | Log |
| 35 `release` | RELEASE | ms | 10.0 | 2000.0 | 300.0 | Log |
| 36 `mix` | WET / DRY | % | 0.0 | 100.0 | 0.0 | Linear |
| 37 `output` | OUTPUT | dB | -24.0 | 24.0 | 0.0 | Linear |
| 38 `bypass` | MASTER BYPASS | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| OUTPUT | dBFS | -60.0 | 0.0 |
| PEAK | - | 0.0 | 1.0 |

**Producer sweet-spot starting numbers**

| Context | CHORUS ENABLE | CHORUS INPUT GAIN | CHORUS TYPE | INTENSITY |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 1.0 | 0.0 dB | 0.0 | 0.0 % |
| 808/Bass | 1.0 | 0.0 dB | 0.0 | 0.0 % |
| Acoustic | 1.0 | 0.0 dB | 0.0 | 0.0 % |
| Master | 1.0 | 0.0 dB | 0.0 | 0.0 % |

### NoteForge

- ParamID count: **17**, Meters: **4**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `speed` | SPEED | ms | 0.1 | 800.0 | 15.0 | Log |
| 1 `transition` | TRANSITION | ms | 0.1 | 800.0 | 120.0 | Log |
| 2 `tolerance` | TOLERANCE | cents | 0.0 | 40.0 | 0.0 | Linear |
| 3 `hold` | HOLD | ms | 0.0 | 300.0 | 0.0 | Linear |
| 4 `vibrato` | VIBRATO | % | 0.0 | 200.0 | 100.0 | Linear |
| 5 `correction` | CORRECTION | % | 0.0 | 100.0 | 0.0 | Linear |
| 6 `key` | KEY | - | 0.0 | 11.0 | 0.0 | Choice |
| 7 `scale` | SCALE | - | 0.0 | 7.0 | 0.0 | Choice |
| 8 `range` | RANGE | - | 0.0 | 5.0 | 2.0 | Choice |
| 9 `reference` | REFERENCE | Hz | 415.3 | 466.16 | 440.0 | Linear |
| 10 `formant` | FORMANT | - | 0.0 | 1.0 | 1.0 | Choice |
| 11 `midi_target` | MIDI TARGET | - | 0.0 | 1.0 | 0.0 | Toggle |
| 12 `ref_tone` | REFERENCE TONE | - | 0.0 | 1.0 | 0.0 | Toggle |
| 13 `ref_level` | REFERENCE TONE LEVEL | dB | -18.0 | 18.0 | 0.0 | Linear |
| 14 `group_octaves` | GROUP OCTAVES | - | 0.0 | 1.0 | 1.0 | Toggle |
| 15 `active` | ACTIVE | - | 0.0 | 1.0 | 1.0 | Toggle |
| 16 `bypass` | BYPASS | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| INPUT | dB | -48.0 | 0.0 |
| OUTPUT | dB | -48.0 | 0.0 |
| DETECTED | Hz | 0.0 | 1400.0 |
| TARGET | Hz | 0.0 | 1400.0 |

**Producer sweet-spot starting numbers**

| Context | SPEED | TRANSITION | TOLERANCE | HOLD |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 15.0 ms | 120.0 ms | 0.0 cents | 0.0 ms |
| 808/Bass | 15.0 ms | 120.0 ms | 0.0 cents | 0.0 ms |
| Acoustic | 15.0 ms | 120.0 ms | 0.0 cents | 0.0 ms |
| Master | 15.0 ms | 120.0 ms | 0.0 cents | 0.0 ms |

### OpticalComp

- ParamID count: **10**, Meters: **3**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `threshold` | THRESHOLD | dB | -40.0 | 0.0 | 0.0 | Linear |
| 1 `ratio` | RATIO | :1 | 1.5 | 12.0 | 1.5 | Log |
| 2 `attack` | ATTACK | ms | 1.0 | 300.0 | 30.0 | Log |
| 3 `release` | RELEASE | ms | 10.0 | 3000.0 | 300.0 | Log |
| 4 `knee` | KNEE | - | 0.0 | 2.0 | 1.0 | Choice |
| 5 `makeup` | MAKEUP | dB | -12.0 | 24.0 | 0.0 | Linear |
| 6 `mix` | MIX | % | 0.0 | 100.0 | 0.0 | Linear |
| 7 `mode` | MODE | - | 0.0 | 2.0 | 0.0 | Choice |
| 8 `sidechain` | SIDECHAIN | - | 0.0 | 2.0 | 0.0 | Choice |
| 9 `bypass` | MASTER BYPASS | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| IN | dB | -60.0 | 0.0 |
| OUT | dB | -60.0 | 0.0 |
| GAIN REDUCTION | dB | -24.0 | 0.0 |

**Producer sweet-spot starting numbers**

| Context | THRESHOLD | RATIO | ATTACK | RELEASE |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | -18 dB | 1.5 :1 | 8 ms | 120 ms |
| 808/Bass | -14 dB | 1.5 :1 | 25 ms | 180 ms |
| Acoustic | -22 dB | 1.5 :1 | 15 ms | 150 ms |
| Master | -9 dB | 1.5 :1 | 30 ms | 250 ms |

### ParametricEq

- ParamID count: **4**, Meters: **4**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `eq_mode` | EQ MODE | - | 0.0 | 2.0 | 0.0 | Choice |
| 1 `global_gain` | GLOBAL GAIN | dB | -12.0 | 12.0 | 0.0 | Linear |
| 2 `analyzer` | ANALYZER | - | 0.0 | 2.0 | 1.0 | Choice |
| 3 `bypass` | MASTER BYPASS | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| IN L | dB | -60.0 | 6.0 |
| IN R | dB | -60.0 | 6.0 |
| OUT L | dB | -60.0 | 6.0 |
| OUT R | dB | -60.0 | 6.0 |

**Producer sweet-spot starting numbers**

| Context | EQ MODE | GLOBAL GAIN | ANALYZER | MASTER BYPASS |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 | 0.0 dB | 1.0 | 0.0 |
| 808/Bass | 0.0 | 0.0 dB | 1.0 | 0.0 |
| Acoustic | 0.0 | 0.0 dB | 1.0 | 0.0 |
| Master | 0.0 | 0.0 dB | 1.0 | 0.0 |

### PeakCitadel

- ParamID count: **20**, Meters: **8**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `mode` | MODE | - | 0.0 | 2.0 | 0.0 | Choice |
| 1 `threshold_l` | THRESHOLD L | dB | -30.0 | 0.0 | 0.0 | Linear |
| 2 `threshold_r` | THRESHOLD R | dB | -30.0 | 0.0 | 0.0 | Linear |
| 3 `threshold_link` | THRESHOLD LINK | - | 0.0 | 1.0 | 1.0 | Toggle |
| 4 `ceiling_l` | OUTPUT CEILING L | dBFS | -12.0 | 0.0 | 0.0 | Linear |
| 5 `ceiling_r` | OUTPUT CEILING R | dBFS | -12.0 | 0.0 | 0.0 | Linear |
| 6 `ceiling_link` | OUTPUT CEILING LINK | - | 0.0 | 1.0 | 1.0 | Toggle |
| 7 `xover1` | XOVER 1 | Hz | 20.0 | 20000.0 | 80.0 | Log |
| 8 `xover2` | XOVER 2 | Hz | 20.0 | 20000.0 | 500.0 | Log |
| 9 `xover3` | XOVER 3 | Hz | 20.0 | 20000.0 | 2500.0 | Log |
| 10 `xover4` | XOVER 4 | Hz | 20.0 | 20000.0 | 8000.0 | Log |
| 11 `isolation` | ISOLATION | % | 0.0 | 100.0 | 0.0 | Linear |
| 12 `master_release` | MASTER RELEASE | ms | 1.0 | 1000.0 | 100.0 | Log |
| 13 `release_mode` | RELEASE BEHAVIOR | - | 0.0 | 1.0 | 1.0 | Choice |
| 14 `profile` | PROFILE | - | 0.0 | 2.0 | 0.0 | Choice |
| 15 `domain` | DOMAIN | - | 0.0 | 2.0 | 0.0 | Choice |
| 16 `dither` | DITHER | - | 0.0 | 2.0 | 0.0 | Choice |
| 17 `quantize` | QUANTIZE | - | 0.0 | 2.0 | 2.0 | Choice |
| 18 `noise_shaping` | NOISE SHAPING | - | 0.0 | 3.0 | 0.0 | Choice |
| 19 `bypass` | MASTER BYPASS | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| GAIN REDUCTION | dB | -30.0 | 0.0 |
| INPUT PEAK | dBFS | -60.0 | 0.0 |
| OUTPUT PEAK | dBFS | -60.0 | 0.0 |
| BAND 1 GR | dB | -30.0 | 0.0 |
| BAND 2 GR | dB | -30.0 | 0.0 |
| BAND 3 GR | dB | -30.0 | 0.0 |
| BAND 4 GR | dB | -30.0 | 0.0 |
| BAND 5 GR | dB | -30.0 | 0.0 |

**Producer sweet-spot starting numbers**

| Context | MODE | THRESHOLD L | THRESHOLD R | THRESHOLD LINK |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 | -18 dB | -18 dB | 1.0 |
| 808/Bass | 0.0 | -14 dB | -14 dB | 1.0 |
| Acoustic | 0.0 | -22 dB | -22 dB | 1.0 |
| Master | 0.0 | -9 dB | -9 dB | 1.0 |

### ReelAura

- ParamID count: **32**, Meters: **1**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `input_l` | INPUT L | dB | -18.0 | 18.0 | 0.0 | Linear |
| 1 `input_r` | INPUT R | dB | -18.0 | 18.0 | 0.0 | Linear |
| 2 `inverse_link` | INVERSE LINK | - | 0.0 | 1.0 | 0.0 | Toggle |
| 3 `character` | TAPE CHARACTER | - | 0.0 | 2.0 | 0.0 | Choice |
| 4 `speed` | SPEED | - | 0.0 | 1.0 | 1.0 | Choice |
| 5 `bias` | BIAS | - | 0.0 | 2.0 | 0.0 | Choice |
| 6 `track` | TRACK SELECT | - | 0.0 | 2.0 | 0.0 | Choice |
| 7 `calibration` | CALIBRATION | dB | -6.0 | 6.0 | 0.0 | Linear |
| 8 `clip_reset` | CLIP RESET | - | 0.0 | 1.0 | 0.0 | Toggle |
| 9 `vu_source` | VU SOURCE | - | 0.0 | 1.0 | 0.0 | Choice |
| 10 `wow_depth` | WOW DEPTH | % | 0.0 | 100.0 | 0.0 | Linear |
| 11 `wow_rate` | WOW RATE | Hz | 0.1 | 4.0 | 0.8 | Log |
| 12 `flutter_depth` | FLUTTER DEPTH | % | 0.0 | 100.0 | 0.0 | Linear |
| 13 `flutter_rate` | FLUTTER RATE | Hz | 4.0 | 20.0 | 9.0 | Log |
| 14 `noise` | NOISE | - | 0.0 | 1.0 | 0.0 | Toggle |
| 15 `noise_level` | NOISE LEVEL | % | 0.0 | 100.0 | 0.0 | Linear |
| 16 `saturation` | SATURATION | % | 0.0 | 100.0 | 0.0 | Linear |
| 17 `output_l` | OUTPUT L | dB | -18.0 | 18.0 | 0.0 | Linear |
| 18 `output_r` | OUTPUT R | dB | -18.0 | 18.0 | 0.0 | Linear |
| 19 `delay_on` | DELAY ON | - | 0.0 | 1.0 | 0.0 | Toggle |
| 20 `delay_type` | DELAY TYPE | - | 0.0 | 2.0 | 0.0 | Choice |
| 21 `delay_routing` | DELAY ROUTING | - | 0.0 | 1.0 | 0.0 | Choice |
| 22 `left_time` | LEFT TIME | ms | 1.0 | 2000.0 | 120.0 | Log |
| 23 `left_sync` | LEFT SYNC | - | 0.0 | 1.0 | 0.0 | Toggle |
| 24 `time_link` | LINK | - | 0.0 | 1.0 | 0.0 | Toggle |
| 25 `right_time` | RIGHT TIME | ms | 1.0 | 2000.0 | 180.0 | Log |
| 26 `right_sync` | RIGHT SYNC | - | 0.0 | 1.0 | 0.0 | Toggle |
| 27 `left_level` | LEFT LEVEL | dB | -60.0 | 6.0 | 0.0 | Linear |
| 28 `right_level` | RIGHT LEVEL | dB | -60.0 | 6.0 | 0.0 | Linear |
| 29 `delay_hp` | HP FILTER | Hz | 20.0 | 2000.0 | 20.0 | Log |
| 30 `delay_lp` | LP FILTER | Hz | 1000.0 | 20000.0 | 20000.0 | Log |
| 31 `bypass` | MASTER BYPASS | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| CLIP | - | 0.0 | 1.0 |

**Producer sweet-spot starting numbers**

| Context | INPUT L | INPUT R | INVERSE LINK | TAPE CHARACTER |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 dB | 0.0 dB | 0.0 | 0.0 |
| 808/Bass | 0.0 dB | 0.0 dB | 0.0 | 0.0 |
| Acoustic | 0.0 dB | 0.0 dB | 0.0 | 0.0 |
| Master | 0.0 dB | 0.0 dB | 0.0 | 0.0 |

### ResonanceGuard

- ParamID count: **28**, Meters: **7**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `threshold` | THRESHOLD | dB | -40.0 | 40.0 | 40.0 | Linear |
| 1 `shape` | SHAPE | - | 0.0 | 100.0 | 50.0 | Linear |
| 2 `tilt` | TILT | dB | -12.0 | 12.0 | 0.0 | Linear |
| 3 `hear_removed` | HEAR REMOVED | - | 0.0 | 1.0 | 0.0 | Toggle |
| 4 `learn` | LEARN INPUT | - | 0.0 | 1.0 | 0.0 | Toggle |
| 5 `use_curve` | USE CURVE | - | 0.0 | 1.0 | 0.0 | Toggle |
| 6 `auto_update` | AUTO UPDATE | - | 0.0 | 1.0 | 0.0 | Toggle |
| 7 `clear` | CLEAR CURVE | - | 0.0 | 1.0 | 0.0 | Toggle |
| 8 `sc_enable` | SC ENABLE | - | 0.0 | 1.0 | 0.0 | Toggle |
| 9 `sc_listen` | SC LISTEN | - | 0.0 | 1.0 | 0.0 | Toggle |
| 10 `sc_follow` | SC FOLLOW | - | 0.0 | 1.0 | 0.0 | Toggle |
| 11 `low_latency` | LOW LATENCY | - | 0.0 | 1.0 | 0.0 | Toggle |
| 12 `stereo` | STEREO MODE | - | 0.0 | 2.0 | 0.0 | Choice |
| 13 `sensitivity` | SENSITIVITY | - | 0.0 | 100.0 | 70.0 | Linear |
| 14 `attack` | ATTACK | ms | 0.1 | 500.0 | 10.0 | Log |
| 15 `release` | RELEASE | ms | 10.0 | 5000.0 | 250.0 | Log |
| 16 `detail` | DETAIL | - | 0.0 | 100.0 | 50.0 | Linear |
| 17 `tilt_freq` | TILT FREQUENCY | Hz | 100.0 | 10000.0 | 2000.0 | Log |
| 18 `smoothing` | SMOOTHING | - | 0.0 | 100.0 | 60.0 | Linear |
| 19 `mix` | MIX | % | 0.0 | 100.0 | 100.0 | Linear |
| 20 `auto_makeup` | AUTO MAKEUP | - | 0.0 | 1.0 | 0.0 | Toggle |
| 21 `output_trim` | OUTPUT TRIM | dB | -12.0 | 12.0 | 0.0 | Linear |
| 22 `limiter` | LIMITER | - | 0.0 | 1.0 | 0.0 | Toggle |
| 23 `balance` | BALANCE | - | -100.0 | 100.0 | 0.0 | Linear |
| 24 `x1` | LOW / LOW-MID | Hz | 50.0 | 1000.0 | 200.0 | Log |
| 25 `x2` | LOW-MID / HIGH-MID | Hz | 500.0 | 6000.0 | 2000.0 | Log |
| 26 `x3` | HIGH-MID / HIGH | Hz | 2000.0 | 16000.0 | 8000.0 | Log |
| 27 `bypass` | MASTER BYPASS | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| REDUCTION | dB | -24.0 | 0.0 |
| LOW | dB | -24.0 | 0.0 |
| LOW-MID | dB | -24.0 | 0.0 |
| HIGH-MID | dB | -24.0 | 0.0 |
| HIGH | dB | -24.0 | 0.0 |
| INPUT | dBFS | -60.0 | 0.0 |
| OUTPUT | dBFS | -60.0 | 0.0 |

**Producer sweet-spot starting numbers**

| Context | THRESHOLD | SHAPE | TILT | HEAR REMOVED |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | -18 dB | 50.0 | 0.0 dB | 0.0 |
| 808/Bass | -14 dB | 50.0 | 0.0 dB | 0.0 |
| Acoustic | -22 dB | 50.0 | 0.0 dB | 0.0 |
| Master | -9 dB | 50.0 | 0.0 dB | 0.0 |

### RoomEraser

- ParamID count: **7**, Meters: **3**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `amount` | AMOUNT | % | 0.0 | 100.0 | 0.0 | Linear |
| 1 `sensitivity` | SENSITIVITY | % | 0.0 | 100.0 | 50.0 | Linear |
| 2 `release` | RELEASE | ms | 20.0 | 500.0 | 120.0 | Log |
| 3 `band_focus` | BAND FOCUS | - | 0.0 | 2.0 | 0.0 | Choice |
| 4 `mix` | MIX | % | 0.0 | 100.0 | 100.0 | Linear |
| 5 `output` | OUTPUT | dB | -12.0 | 12.0 | 0.0 | Linear |
| 6 `bypass` | MASTER BYPASS | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| IN | dB | -60.0 | 6.0 |
| OUT | dB | -60.0 | 6.0 |
| ROOM REDUCTION | dB | -24.0 | 0.0 |

**Producer sweet-spot starting numbers**

| Context | AMOUNT | SENSITIVITY | RELEASE | BAND FOCUS |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 % | 50.0 % | 120 ms | 0.0 |
| 808/Bass | 0.0 % | 50.0 % | 180 ms | 0.0 |
| Acoustic | 0.0 % | 50.0 % | 150 ms | 0.0 |
| Master | 0.0 % | 50.0 % | 250 ms | 0.0 |

### SilkContour

- ParamID count: **24**, Meters: **2**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `low_freq` | LOW FREQ | - | 0.0 | 3.0 | 2.0 | Choice |
| 1 `low_boost` | LOW BOOST | - | 0.0 | 10.0 | 0.0 | Linear |
| 2 `low_atten` | LOW ATTEN | - | 0.0 | 10.0 | 0.0 | Linear |
| 3 `high_boost` | HIGH BOOST | - | 0.0 | 10.0 | 0.0 | Linear |
| 4 `high_freq` | HIGH FREQ | - | 0.0 | 6.0 | 4.0 | Choice |
| 5 `bandwidth` | BANDWIDTH | - | 0.0 | 2.0 | 1.0 | Choice |
| 6 `high_atten` | HIGH ATTEN | - | 0.0 | 10.0 | 0.0 | Linear |
| 7 `atten_freq` | ATTEN FREQ | - | 0.0 | 2.0 | 1.0 | Choice |
| 8 `bb_eq_in` | BROADBAND EQ IN | - | 0.0 | 1.0 | 1.0 | Toggle |
| 9 `bb_noise` | BROADBAND NOISE FILTER | - | 0.0 | 2.0 | 0.0 | Choice |
| 10 `bb_trim` | BROADBAND OUTPUT TRIM | dB | -18.0 | 18.0 | 0.0 | Linear |
| 11 `bb_clip_reset` | BROADBAND CLIP RESET | - | 0.0 | 1.0 | 0.0 | Toggle |
| 12 `bb_bypass` | BROADBAND BYPASS | - | 0.0 | 1.0 | 0.0 | Toggle |
| 13 `lm_boost` | LOW-MID BOOST | - | 0.0 | 10.0 | 0.0 | Linear |
| 14 `lm_freq` | LOW-MID FREQ | - | 0.0 | 4.0 | 2.0 | Choice |
| 15 `mid_dip` | MID DIP | - | 0.0 | 10.0 | 0.0 | Linear |
| 16 `dip_freq` | MID DIP FREQ | - | 0.0 | 10.0 | 4.0 | Choice |
| 17 `hm_boost` | HIGH-MID BOOST | - | 0.0 | 10.0 | 0.0 | Linear |
| 18 `hm_freq` | HIGH-MID FREQ | - | 0.0 | 4.0 | 2.0 | Choice |
| 19 `md_eq_in` | MIDRANGE EQ IN | - | 0.0 | 1.0 | 1.0 | Toggle |
| 20 `md_noise` | MIDRANGE NOISE FILTER | - | 0.0 | 2.0 | 0.0 | Choice |
| 21 `md_trim` | MIDRANGE OUTPUT TRIM | dB | -18.0 | 18.0 | 0.0 | Linear |
| 22 `md_clip_reset` | MIDRANGE CLIP RESET | - | 0.0 | 1.0 | 0.0 | Toggle |
| 23 `md_bypass` | MIDRANGE BYPASS | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| BROADBAND CLIP | - | 0.0 | 1.0 |
| MIDRANGE CLIP | - | 0.0 | 1.0 |

**Producer sweet-spot starting numbers**

| Context | LOW FREQ | LOW BOOST | LOW ATTEN | HIGH BOOST |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 2.0 | 0.0 | 0.0 | 0.0 |
| 808/Bass | 2.0 | 0.0 | 0.0 | 0.0 |
| Acoustic | 2.0 | 0.0 | 0.0 | 0.0 |
| Master | 2.0 | 0.0 | 0.0 | 0.0 |

### Sipa

- ParamID count: **21**, Meters: **2**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `width` | WIDTH | % | 0.0 | 200.0 | 100.0 | Linear |
| 1 `width_preset` | WIDTH PRESET | - | 0.0 | 3.0 | 1.0 | Choice |
| 2 `center_focus` | CENTER FOCUS | - | 0.0 | 100.0 | 0.0 | Linear |
| 3 `depth` | DEPTH | - | 0.0 | 100.0 | 0.0 | Linear |
| 4 `pan_law` | PAN LAW | dB | -24.0 | 24.0 | 0.0 | Linear |
| 5 `phase_rotate` | PHASE ROTATE | deg | -180.0 | 180.0 | 0.0 | Linear |
| 6 `invert_l` | INVERT L | - | 0.0 | 1.0 | 0.0 | Toggle |
| 7 `invert_r` | INVERT R | - | 0.0 | 1.0 | 0.0 | Toggle |
| 8 `swap` | SWAP L/R | - | 0.0 | 1.0 | 0.0 | Toggle |
| 9 `stereo_mode` | STEREO MODE | - | 0.0 | 3.0 | 0.0 | Choice |
| 10 `mono_bass` | MONO BASS | - | 0.0 | 1.0 | 0.0 | Toggle |
| 11 `mono_bass_freq` | MONO BASS FREQ | Hz | 20.0 | 500.0 | 120.0 | Log |
| 12 `ms_balance` | MID / SIDE BALANCE | - | -100.0 | 100.0 | 0.0 | Linear |
| 13 `harmonic_width` | HARMONIC WIDTH | - | 0.0 | 100.0 | 0.0 | Linear |
| 14 `air_enhance` | AIR ENHANCE | - | 0.0 | 100.0 | 0.0 | Linear |
| 15 `filter_side` | FILTER SIDE | - | 0.0 | 1.0 | 0.0 | Toggle |
| 16 `hpf_side` | HPF SIDE | Hz | 20.0 | 1000.0 | 20.0 | Log |
| 17 `lpf_side` | LPF SIDE | Hz | 1000.0 | 20000.0 | 20000.0 | Log |
| 18 `dynamic_width` | DYNAMIC WIDTH | - | 0.0 | 100.0 | 0.0 | Linear |
| 19 `output_trim` | OUTPUT TRIM | dB | -6.0 | 6.0 | 0.0 | Linear |
| 20 `bypass` | BYPASS | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| L | dB | -60.0 | 6.0 |
| R | dB | -60.0 | 6.0 |

**Producer sweet-spot starting numbers**

| Context | WIDTH | WIDTH PRESET | CENTER FOCUS | DEPTH |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 100.0 % | 1.0 | 0.0 | 0.0 |
| 808/Bass | 100.0 % | 1.0 | 0.0 | 0.0 |
| Acoustic | 100.0 % | 1.0 | 0.0 | 0.0 |
| Master | 100.0 % | 1.0 | 0.0 | 0.0 |

### StereoDelay

- ParamID count: **19**, Meters: **3**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `time_l_div` | TIME L (NOTE) | - | 0.0 | 16.0 | 7.0 | Choice |
| 1 `time_l_ms` | TIME L (MS) | ms | 1.0 | 4000.0 | 250.0 | Log |
| 2 `feedback_l` | FEEDBACK L | % | 0.0 | 100.0 | 0.0 | Linear |
| 3 `feedback_r` | FEEDBACK R | % | 0.0 | 100.0 | 0.0 | Linear |
| 4 `time_r_div` | TIME R (NOTE) | - | 0.0 | 16.0 | 7.0 | Choice |
| 5 `time_r_ms` | TIME R (MS) | ms | 1.0 | 4000.0 | 375.0 | Log |
| 6 `delay_mode` | DELAY MODE | - | 0.0 | 3.0 | 0.0 | Choice |
| 7 `sync` | SYNC | - | 0.0 | 1.0 | 1.0 | Toggle |
| 8 `tempo_source` | TEMPO / SYNC | - | 0.0 | 1.0 | 0.0 | Choice |
| 9 `bpm` | BPM | - | 20.0 | 300.0 | 120.0 | Linear |
| 10 `hpf` | HPF | Hz | 20.0 | 1000.0 | 20.0 | Log |
| 11 `lpf` | LPF | Hz | 1000.0 | 20000.0 | 20000.0 | Log |
| 12 `mix` | MIX | % | 0.0 | 100.0 | 0.0 | Linear |
| 13 `width` | WIDTH | % | 0.0 | 100.0 | 100.0 | Linear |
| 14 `mod_depth` | MOD DEPTH | % | 0.0 | 100.0 | 0.0 | Linear |
| 15 `mod_rate` | MOD RATE | Hz | 0.01 | 10.0 | 0.5 | Log |
| 16 `diffusion` | DIFFUSION | % | 0.0 | 100.0 | 0.0 | Linear |
| 17 `damping` | DAMPING | % | 0.0 | 100.0 | 0.0 | Linear |
| 18 `bypass` | MASTER BYPASS | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| IN | dB | -60.0 | 6.0 |
| OUT | dB | -60.0 | 6.0 |
| TEMPO | bpm | 20.0 | 300.0 |

**Producer sweet-spot starting numbers**

| Context | TIME L (NOTE) | TIME L (MS) | FEEDBACK L | FEEDBACK R |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 7.0 | 250.0 ms | 0.0 % | 0.0 % |
| 808/Bass | 7.0 | 250.0 ms | 0.0 % | 0.0 % |
| Acoustic | 7.0 | 250.0 ms | 0.0 % | 0.0 % |
| Master | 7.0 | 250.0 ms | 0.0 % | 0.0 % |

### StrikeClamp

- ParamID count: **14**, Meters: **2**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `input` | INPUT | dB | -24.0 | 24.0 | 0.0 | Linear |
| 1 `output` | OUTPUT | dB | -24.0 | 24.0 | 0.0 | Linear |
| 2 `attack` | ATTACK | - | 1.0 | 7.0 | 1.0 | Linear |
| 3 `ratio` | RATIO | - | 0.0 | 4.0 | 0.0 | Choice |
| 4 `release` | RELEASE | - | 1.0 | 7.0 | 1.0 | Linear |
| 5 `model` | MODEL | - | 0.0 | 1.0 | 0.0 | Choice |
| 6 `compression` | COMPRESSION | - | 0.0 | 1.0 | 0.0 | Toggle |
| 7 `auto_makeup` | AUTO MAKEUP | - | 0.0 | 1.0 | 0.0 | Toggle |
| 8 `mix` | MIX | % | 0.0 | 100.0 | 0.0 | Linear |
| 9 `trim` | POST-MIX TRIM | dB | -18.0 | 18.0 | 0.0 | Linear |
| 10 `analog_noise` | ANALOG NOISE | - | 0.0 | 2.0 | 0.0 | Choice |
| 11 `meter` | METER | - | 0.0 | 2.0 | 0.0 | Choice |
| 12 `clip_reset` | CLIP / OVER RESET | - | 0.0 | 1.0 | 0.0 | Toggle |
| 13 `bypass` | MASTER BYPASS | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| GAIN REDUCTION | dB | -30.0 | 0.0 |
| OUTPUT | dBFS | -60.0 | 0.0 |

**Producer sweet-spot starting numbers**

| Context | INPUT | OUTPUT | ATTACK | RATIO |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 dB | 0.0 dB | 1.0 | 0.0 |
| 808/Bass | 0.0 dB | 0.0 dB | 1.0 | 0.0 |
| Acoustic | 0.0 dB | 0.0 dB | 1.0 | 0.0 |
| Master | 0.0 dB | -0.3 dB | 1.0 | 0.0 |

### SubArchitect

- ParamID count: **28**, Meters: **10**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `sub_drive` | SUB-HARMONIC DRIVE | dB | -12.0 | 24.0 | 0.0 | Linear |
| 1 `punch` | 808 PUNCH / ATTACK | % | 0.0 | 100.0 | 0.0 | Linear |
| 2 `tightness` | SUB TIGHTNESS / DECAY | % | 0.0 | 100.0 | 0.0 | Linear |
| 3 `trim` | OUTPUT TRIM | dB | -12.0 | 12.0 | 0.0 | Linear |
| 4 `soft_clip` | SOFT CLIP | - | 0.0 | 1.0 | 0.0 | Toggle |
| 5 `hard_clip` | HARD CLIP | - | 0.0 | 1.0 | 0.0 | Toggle |
| 6 `character` | CHARACTER | - | 0.0 | 5.0 | 0.0 | Choice |
| 7 `duck_on` | KICK / 808 DUCK | - | 0.0 | 1.0 | 0.0 | Toggle |
| 8 `duck_amount` | DUCK AMOUNT | dB | 0.0 | 12.0 | 0.0 | Linear |
| 9 `duck_attack` | DUCK ATTACK | ms | 0.1 | 30.0 | 5.0 | Log |
| 10 `duck_release` | DUCK RELEASE | ms | 10.0 | 500.0 | 100.0 | Log |
| 11 `phase_on` | SUB PHASE ALIGN | - | 0.0 | 1.0 | 0.0 | Toggle |
| 12 `invert` | INVERT | - | 0.0 | 1.0 | 0.0 | Toggle |
| 13 `link_lr` | LINK L+R | - | 0.0 | 1.0 | 1.0 | Toggle |
| 14 `phase_angle` | PHASE ANGLE | deg | 0.0 | 180.0 | 0.0 | Linear |
| 15 `track_on` | FUNDAMENTAL TRACKING | - | 0.0 | 1.0 | 0.0 | Toggle |
| 16 `track_mode` | TRACKING MODE | - | 0.0 | 1.0 | 0.0 | Choice |
| 17 `track_sens` | TRACKING SENSITIVITY | - | 0.0 | 100.0 | 50.0 | Linear |
| 18 `manual_hz` | MANUAL NOTE | Hz | 25.0 | 150.0 | 50.0 | Log |
| 19 `lowcut_on` | LOW-CUT CLEANUP | - | 0.0 | 1.0 | 0.0 | Toggle |
| 20 `lowcut_freq` | LOW-CUT FREQ | Hz | 20.0 | 500.0 | 20.0 | Log |
| 21 `harm2` | 2ND ORDER HARMONICS | % | 0.0 | 100.0 | 0.0 | Linear |
| 22 `harm_weight` | HARMONICS WEIGHT | - | 0.0 | 100.0 | 0.0 | Linear |
| 23 `mix` | DRY / WET MIX | % | 0.0 | 100.0 | 0.0 | Linear |
| 24 `mono_maker` | MONO-MAKER | % | 0.0 | 100.0 | 0.0 | Linear |
| 25 `mono_cutoff` | MONO-MAKER CUTOFF | Hz | 60.0 | 180.0 | 120.0 | Log |
| 26 `oversampling` | OVERSAMPLING | - | 0.0 | 3.0 | 0.0 | Choice |
| 27 `quality` | PROCESS QUALITY | - | 0.0 | 3.0 | 1.0 | Choice |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| INPUT | dB | -60.0 | 0.0 |
| OUTPUT | dB | -60.0 | 0.0 |
| PEAK | dB | -60.0 | 0.0 |
| HEADROOM | dB | 0.0 | 60.0 |
| FUNDAMENTAL | Hz | 0.0 | 250.0 |
| SUB LEVEL | dB | -60.0 | 0.0 |
| DUCK | dB | -12.0 | 0.0 |
| MONO-LOCK | - | 0.0 | 1.0 |
| PHASE ALIGNED | - | 0.0 | 1.0 |
| CLIPPING | dB | -12.0 | 0.0 |

**Producer sweet-spot starting numbers**

| Context | SUB-HARMONIC DRIVE | 808 PUNCH / ATTACK | SUB TIGHTNESS / DECAY | OUTPUT TRIM |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 dB | 0.0 % | 0.0 % | 0.0 dB |
| 808/Bass | 0.0 dB | 0.0 % | 0.0 % | 0.0 dB |
| Acoustic | 0.0 dB | 0.0 % | 0.0 % | 0.0 dB |
| Master | 0.0 dB | 0.0 % | 0.0 % | 0.0 dB |

### ThroatShift

- ParamID count: **25**, Meters: **2**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `flatten` | FLATTEN | - | 0.0 | 1.0 | 0.0 | Toggle |
| 1 `flatten_note` | FLATTEN NOTE | - | 0.0 | 36.0 | 9.0 | Choice |
| 2 `range` | RANGE | - | 0.0 | 2.0 | 0.0 | Choice |
| 3 `pitch` | PITCH | st | -24.0 | 24.0 | 0.0 | Linear |
| 4 `pitch_m1` | PITCH M1 | % | -100.0 | 100.0 | 0.0 | Linear |
| 5 `pitch_m2` | PITCH M2 | % | -100.0 | 100.0 | 0.0 | Linear |
| 6 `pitch_am` | PITCH AM | % | -100.0 | 100.0 | 0.0 | Linear |
| 7 `pitch_pt` | PITCH PT | % | -100.0 | 100.0 | 0.0 | Linear |
| 8 `center` | CENTER LINK OFFSET | st | -24.0 | 24.0 | 0.0 | Linear |
| 9 `fine` | FINE | - | 0.0 | 1.0 | 0.0 | Toggle |
| 10 `formant` | FORMANT | st | -12.0 | 12.0 | 0.0 | Linear |
| 11 `formant_m1` | FORMANT M1 | % | -100.0 | 100.0 | 0.0 | Linear |
| 12 `formant_m2` | FORMANT M2 | % | -100.0 | 100.0 | 0.0 | Linear |
| 13 `formant_am` | FORMANT AM | % | -100.0 | 100.0 | 0.0 | Linear |
| 14 `formant_pt` | FORMANT PT | % | -100.0 | 100.0 | 0.0 | Linear |
| 15 `mix` | MIX | % | 0.0 | 100.0 | 0.0 | Linear |
| 16 `am_live` | AM LIVE INPUT | - | 0.0 | 1.0 | 1.0 | Toggle |
| 17 `am_attack` | AM ATTACK | ms | 1.0 | 200.0 | 10.0 | Log |
| 18 `am_release` | AM RELEASE | ms | 10.0 | 1000.0 | 120.0 | Log |
| 19 `am_level` | AM LEVEL | - | 0.0 | 1.0 | 1.0 | Linear |
| 20 `pt_live` | PT LIVE INPUT | - | 0.0 | 1.0 | 1.0 | Toggle |
| 21 `pt_smooth` | PT SMOOTH | - | 0.0 | 100.0 | 0.0 | Linear |
| 22 `pt_offset` | PT OFFSET | - | -1.0 | 1.0 | 0.0 | Linear |
| 23 `pt_level` | PT LEVEL | - | 0.0 | 1.0 | 1.0 | Linear |
| 24 `bypass` | BYPASS | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| AM | - | 0.0 | 1.0 |
| DETECTED | Hz | 0.0 | 1000.0 |

**Producer sweet-spot starting numbers**

| Context | FLATTEN | FLATTEN NOTE | RANGE | PITCH |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 | 9.0 | 0.0 | 0.0 st |
| 808/Bass | 0.0 | 9.0 | 0.0 | 0.0 st |
| Acoustic | 0.0 | 9.0 | 0.0 | 0.0 st |
| Master | 0.0 | 9.0 | 0.0 | 0.0 st |

### TubePreamp

- ParamID count: **12**, Meters: **2**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `gain` | GAIN | dB | -20.0 | 40.0 | 0.0 | Linear |
| 1 `bass` | BASS | dB | -12.0 | 12.0 | 0.0 | Linear |
| 2 `mid` | MID | dB | -12.0 | 12.0 | 0.0 | Linear |
| 3 `treble` | TREBLE | dB | -12.0 | 12.0 | 0.0 | Linear |
| 4 `output` | OUTPUT | dB | -12.0 | 24.0 | 0.0 | Linear |
| 5 `tube_stage` | TUBE STAGE | - | 0.0 | 2.0 | 0.0 | Choice |
| 6 `drive` | DRIVE | - | 0.0 | 10.0 | 0.0 | Linear |
| 7 `character` | CHARACTER | - | 0.0 | 2.0 | 0.0 | Choice |
| 8 `presence` | PRESENCE | - | 0.0 | 10.0 | 0.0 | Linear |
| 9 `hpf` | HPF | Hz | 20.0 | 160.0 | 20.0 | Log |
| 10 `lpf` | LPF | Hz | 5000.0 | 20000.0 | 20000.0 | Log |
| 11 `bypass` | MASTER BYPASS | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| IN | dB | -60.0 | 6.0 |
| OUT | dB | -60.0 | 6.0 |

**Producer sweet-spot starting numbers**

| Context | GAIN | BASS | MID | TREBLE |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 dB | 0.0 dB | 0.0 dB | 0.0 dB |
| 808/Bass | 0.0 dB | 0.0 dB | 0.0 dB | 0.0 dB |
| Acoustic | 0.0 dB | 0.0 dB | 0.0 dB | 0.0 dB |
| Master | 0.0 dB | 0.0 dB | 0.0 dB | 0.0 dB |

### VcaComp

- ParamID count: **10**, Meters: **3**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `threshold` | THRESHOLD | dB | -60.0 | 0.0 | 0.0 | Linear |
| 1 `ratio` | RATIO | :1 | 1.0 | 20.0 | 1.0 | Log |
| 2 `attack` | ATTACK | ms | 0.1 | 30.0 | 10.0 | Log |
| 3 `release` | RELEASE | ms | 10.0 | 500.0 | 120.0 | Log |
| 4 `knee` | KNEE | - | 0.0 | 100.0 | 50.0 | Linear |
| 5 `makeup` | MAKEUP | dB | -12.0 | 24.0 | 0.0 | Linear |
| 6 `mix` | MIX | % | 0.0 | 100.0 | 0.0 | Linear |
| 7 `mode` | MODE | - | 0.0 | 2.0 | 0.0 | Choice |
| 8 `sidechain` | SIDECHAIN | - | 0.0 | 2.0 | 0.0 | Choice |
| 9 `bypass` | MASTER BYPASS | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| IN | dB | -60.0 | 6.0 |
| OUT | dB | -60.0 | 6.0 |
| GAIN REDUCTION | dB | -20.0 | 0.0 |

**Producer sweet-spot starting numbers**

| Context | THRESHOLD | RATIO | ATTACK | RELEASE |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | -18 dB | 1.0 :1 | 8 ms | 120 ms |
| 808/Bass | -14 dB | 1.0 :1 | 25 ms | 180 ms |
| Acoustic | -22 dB | 1.0 :1 | 15 ms | 150 ms |
| Master | -9 dB | 1.0 :1 | 30 ms | 250 ms |

### VoiceCircuit

- ParamID count: **47**, Meters: **6**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `voice_source` | VOICE SOURCE | - | 0.0 | 1.0 | 0.0 | Choice |
| 1 `voice_gate` | VOICE GATE | dB | -80.0 | 0.0 | -80.0 | Linear |
| 2 `voice_gain` | VOICE GAIN | dB | -24.0 | 24.0 | 0.0 | Linear |
| 3 `carrier_source` | CARRIER SOURCE | - | 0.0 | 1.0 | 0.0 | Choice |
| 4 `carrier_drive` | CARRIER DRIVE | - | 0.0 | 100.0 | 0.0 | Linear |
| 5 `carrier_gain` | CARRIER GAIN | dB | -24.0 | 24.0 | 0.0 | Linear |
| 6 `note_source` | NOTE SOURCE | - | 0.0 | 1.0 | 1.0 | Choice |
| 7 `min_note` | MIN NOTE | - | 24.0 | 72.0 | 36.0 | Linear |
| 8 `note_tolerance` | NOTE TOLERANCE | cents | 0.0 | 100.0 | 30.0 | Linear |
| 9 `arp_on` | ARPEGGIATOR | - | 0.0 | 1.0 | 0.0 | Toggle |
| 10 `arp_range` | ARP RANGE | oct | 1.0 | 3.0 | 1.0 | Linear |
| 11 `arp_direction` | ARP DIRECTION | - | 0.0 | 3.0 | 0.0 | Choice |
| 12 `arp_rate` | ARP RATE | - | 0.0 | 3.0 | 2.0 | Choice |
| 13 `arp_sync` | ARP SYNC | - | 0.0 | 1.0 | 1.0 | Toggle |
| 14 `root` | ROOT | - | 0.0 | 11.0 | 0.0 | Choice |
| 15 `scale` | SCALE | - | 0.0 | 5.0 | 0.0 | Choice |
| 16 `lock` | LOCK | - | 0.0 | 1.0 | 0.0 | Toggle |
| 17 `a_to_mix` | A -> MIX | % | 0.0 | 100.0 | 100.0 | Linear |
| 18 `b_to_mix` | B -> MIX | % | 0.0 | 100.0 | 100.0 | Linear |
| 19 `routing` | ROUTING | - | 0.0 | 1.0 | 0.0 | Choice |
| 20 `voice_level` | VOICE LEVEL | dB | -60.0 | 6.0 | 0.0 | Linear |
| 21 `synth_level` | SYNTH LEVEL | dB | -60.0 | 6.0 | -60.0 | Linear |
| 22 `processed_level` | PROCESSED LEVEL | dB | -60.0 | 6.0 | -60.0 | Linear |
| 23 `voice_tone` | VOICE TONE | - | -100.0 | 100.0 | 0.0 | Linear |
| 24 `synth_tone` | SYNTH TONE | - | -100.0 | 100.0 | 0.0 | Linear |
| 25 `processed_tone` | PROCESSED TONE | - | -100.0 | 100.0 | 0.0 | Linear |
| 26 `limiter` | LIMITER | - | 0.0 | 1.0 | 0.0 | Toggle |
| 27 `breath` | BREATH | - | 0.0 | 100.0 | 0.0 | Linear |
| 28 `clarity` | CLARITY | - | 0.0 | 100.0 | 0.0 | Linear |
| 29 `correction` | CORRECTION | % | 0.0 | 100.0 | 0.0 | Linear |
| 30 `harmonics` | HARMONICS | - | 0.0 | 100.0 | 0.0 | Linear |
| 31 `mix` | MIX | % | 0.0 | 100.0 | 0.0 | Linear |
| 32 `output` | OUTPUT | dB | -24.0 | 24.0 | 0.0 | Linear |
| 33 `chorus_on` | CHORUS | - | 0.0 | 1.0 | 0.0 | Toggle |
| 34 `chorus_mix` | CHORUS MIX | % | 0.0 | 100.0 | 0.0 | Linear |
| 35 `delay_on` | DELAY | - | 0.0 | 1.0 | 0.0 | Toggle |
| 36 `delay_filter` | DELAY FILTER | Hz | 200.0 | 20000.0 | 20000.0 | Log |
| 37 `delay_time` | DELAY TIME | ms | 1.0 | 2000.0 | 250.0 | Log |
| 38 `delay_sync` | DELAY SYNC | - | 0.0 | 1.0 | 0.0 | Toggle |
| 39 `delay_feedback` | DELAY FEEDBACK | % | 0.0 | 95.0 | 30.0 | Linear |
| 40 `delay_mix` | DELAY MIX | % | 0.0 | 100.0 | 0.0 | Linear |
| 41 `reverb_on` | REVERB | - | 0.0 | 1.0 | 0.0 | Toggle |
| 42 `reverb_size` | REVERB SIZE | - | 0.0 | 100.0 | 50.0 | Linear |
| 43 `reverb_mix` | REVERB MIX | % | 0.0 | 100.0 | 0.0 | Linear |
| 44 `drive_on` | DRIVE | - | 0.0 | 1.0 | 0.0 | Toggle |
| 45 `drive_amount` | DRIVE AMOUNT | - | 0.0 | 100.0 | 0.0 | Linear |
| 46 `bypass` | BYPASS | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| VOICE | dB | -60.0 | 0.0 |
| SYNTH | dB | -60.0 | 0.0 |
| PROCESSED | dB | -60.0 | 0.0 |
| PEAK | dB | -60.0 | 0.0 |
| NOTE | Hz | 0.0 | 2000.0 |
| LIMITER | dB | -24.0 | 0.0 |

**Producer sweet-spot starting numbers**

| Context | VOICE SOURCE | VOICE GATE | VOICE GAIN | CARRIER SOURCE |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 | -80.0 dB | 0.0 dB | 0.0 |
| 808/Bass | 0.0 | -80.0 dB | 0.0 dB | 0.0 |
| Acoustic | 0.0 | -80.0 dB | 0.0 dB | 0.0 |
| Master | 0.0 | -80.0 dB | 0.0 dB | 0.0 |

### VoicePress

- ParamID count: **8**, Meters: **7**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `gate` | GATE | dB | -80.0 | 0.0 | -80.0 | Linear |
| 1 `compression` | COMPRESSION | dB | 0.0 | 40.0 | 0.0 | Linear |
| 2 `ceiling` | OUTPUT CEILING | dBFS | -20.0 | 0.0 | 0.0 | Linear |
| 3 `link` | COMP + CEILING LINK | - | 0.0 | 1.0 | 0.0 | Toggle |
| 4 `signal_path` | SIGNAL PATH | - | 0.0 | 1.0 | 0.0 | Choice |
| 5 `reset_input` | RESET INPUT PEAK | - | 0.0 | 1.0 | 0.0 | Toggle |
| 6 `reset_output` | RESET OUTPUT PEAK | - | 0.0 | 1.0 | 0.0 | Toggle |
| 7 `bypass` | MASTER BYPASS | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| INPUT LEVEL | dBFS | -60.0 | 0.0 |
| GATE REDUCTION | dB | -40.0 | 0.0 |
| COMP REDUCTION | dB | -40.0 | 0.0 |
| TOTAL REDUCTION | dB | -40.0 | 0.0 |
| OUTPUT PEAK L | dBFS | -60.0 | 0.0 |
| OUTPUT PEAK R | dBFS | -60.0 | 0.0 |
| INPUT PEAK | dBFS | -60.0 | 0.0 |

**Producer sweet-spot starting numbers**

| Context | GATE | COMPRESSION | OUTPUT CEILING | COMP + CEILING LINK |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | -80.0 dB | 0.0 dB | 0.0 dBFS | 0.0 |
| 808/Bass | -80.0 dB | 0.0 dB | 0.0 dBFS | 0.0 |
| Acoustic | -80.0 dB | 0.0 dB | 0.0 dBFS | 0.0 |
| Master | -80.0 dB | 0.0 dB | 0.0 dBFS | 0.0 |

### VoiceVeil

- ParamID count: **6**, Meters: **4**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `reduction` | NOISE REDUCTION | - | 0.0 | 100.0 | 0.0 | Linear |
| 1 `model` | PROCESSING MODEL | - | 0.0 | 2.0 | 0.0 | Choice |
| 2 `analysis` | ANALYSIS | - | 0.0 | 1.0 | 0.0 | Choice |
| 3 `reset` | RESET HISTORY | - | 0.0 | 1.0 | 0.0 | Toggle |
| 4 `width` | STEREO WIDTH | % | 0.0 | 100.0 | 100.0 | Linear |
| 5 `bypass` | BYPASS | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| INPUT | dB | -100.0 | 0.0 |
| REDUCTION | dB | -40.0 | 0.0 |
| NOISE FLOOR | dB | -120.0 | 0.0 |
| OUTPUT | dB | -100.0 | 0.0 |

**Producer sweet-spot starting numbers**

| Context | NOISE REDUCTION | PROCESSING MODEL | ANALYSIS | RESET HISTORY |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 | 0.0 | 0.0 | 0.0 |
| 808/Bass | 0.0 | 0.0 | 0.0 | 0.0 |
| Acoustic | 0.0 | 0.0 | 0.0 | 0.0 |
| Master | 0.0 | 0.0 | 0.0 | 0.0 |

### Vpra

- ParamID count: **26**, Meters: **9**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `low_cut` | LOW CUT | Hz | 20.0 | 300.0 | 20.0 | Log |
| 1 `body` | BODY | dB | -12.0 | 12.0 | 0.0 | Linear |
| 2 `mud` | MUD CONTROL | dB | -12.0 | 12.0 | 0.0 | Linear |
| 3 `presence` | PRESENCE | dB | -12.0 | 12.0 | 0.0 | Linear |
| 4 `brightness` | BRIGHTNESS | dB | -12.0 | 12.0 | 0.0 | Linear |
| 5 `air` | AIR | dB | -12.0 | 12.0 | 0.0 | Linear |
| 6 `res_mode` | RESONANCE MODE | - | 0.0 | 2.0 | 0.0 | Choice |
| 7 `res_freq` | RESONANCE FREQ | Hz | 100.0 | 10000.0 | 1000.0 | Log |
| 8 `res_q` | RESONANCE Q | - | 0.5 | 10.0 | 2.0 | Log |
| 9 `res_amount` | RESONANCE AMOUNT | dB | -12.0 | 12.0 | 0.0 | Linear |
| 10 `deres_mode` | DE-RESONATE | - | 0.0 | 2.0 | 0.0 | Choice |
| 11 `deres_freq` | DE-RESONATE FREQ | Hz | 100.0 | 10000.0 | 3000.0 | Log |
| 12 `deres_q` | DE-RESONATE Q | - | 0.5 | 10.0 | 4.0 | Log |
| 13 `deres_amount` | DE-RESONATE AMOUNT | % | 0.0 | 100.0 | 0.0 | Linear |
| 14 `sat_mode` | SATURATION | - | 0.0 | 2.0 | 0.0 | Choice |
| 15 `sat_drive` | DRIVE | - | 0.0 | 100.0 | 0.0 | Linear |
| 16 `sat_mix` | SATURATION MIX | % | 0.0 | 100.0 | 0.0 | Linear |
| 17 `eq_focus` | EQ FOCUS | - | 0.0 | 2.0 | 0.0 | Choice |
| 18 `stereo_mode` | STEREO IMAGE | - | 0.0 | 2.0 | 1.0 | Choice |
| 19 `width` | WIDTH | % | 0.0 | 200.0 | 100.0 | Linear |
| 20 `center` | CENTER | - | -100.0 | 100.0 | 0.0 | Linear |
| 21 `proc_mode` | PROCESSING MODE | - | 0.0 | 2.0 | 0.0 | Choice |
| 22 `output` | OUTPUT | dB | -12.0 | 12.0 | 0.0 | Linear |
| 23 `analyzer` | ANALYZER | - | 0.0 | 2.0 | 0.0 | Choice |
| 24 `map_view` | RESONANCE MAP | - | 0.0 | 2.0 | 0.0 | Choice |
| 25 `bypass` | BYPASS | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| IN L | dB | -60.0 | 0.0 |
| IN R | dB | -60.0 | 0.0 |
| OUT L | dB | -60.0 | 0.0 |
| OUT R | dB | -60.0 | 0.0 |
| BODY | dB | -60.0 | 0.0 |
| PRESENCE | dB | -60.0 | 0.0 |
| AIR | dB | -60.0 | 0.0 |
| DE-RESONATE | dB | -18.0 | 0.0 |
| OUTPUT | dB | -48.0 | 0.0 |

**Producer sweet-spot starting numbers**

| Context | LOW CUT | BODY | MUD CONTROL | PRESENCE |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 20.0 Hz | 0.0 dB | 0.0 dB | 0.0 dB |
| 808/Bass | 20.0 Hz | 0.0 dB | 0.0 dB | 0.0 dB |
| Acoustic | 20.0 Hz | 0.0 dB | 0.0 dB | 0.0 dB |
| Master | 20.0 Hz | 0.0 dB | 0.0 dB | 0.0 dB |

## Streets - Character / Lo-Fi / Pitch

### Auditor

- ParamID count: **18**, Meters: **10**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `channels` | Channels | - | 0.0 | 2.0 | 0.0 | Choice |
| 1 `shorttime` | Short Time | - | 0.0 | 7.0 | 3.0 | Choice |
| 2 `shortmax` | Short Max | LUFS | -37.0 | -12.0 | -37.0 | Linear |
| 3 `shortmin` | Short Min | LUFS | -91.0 | -12.0 | -91.0 | Linear |
| 4 `truepeakmax` | True Peak Max | dBTP | -25.0 | 0.0 | -1.0 | Linear |
| 5 `target` | Target | LUFS | -34.0 | -9.0 | -24.0 | Linear |
| 6 `scale` | Scale | - | 0.0 | 4.0 | 2.0 | Choice |
| 7 `lpfon` | Low-Pass | - | 0.0 | 1.0 | 0.0 | Toggle |
| 8 `lpffreq` | Low-Pass Freq | Hz | 2000.0 | 18000.0 | 10000.0 | Log |
| 9 `lpfslope` | Low-Pass Slope | - | 0.0 | 1.0 | 0.0 | Choice |
| 10 `hpfon` | High-Pass | - | 0.0 | 1.0 | 0.0 | Toggle |
| 11 `hpffreq` | High-Pass Freq | Hz | 20.0 | 2000.0 | 120.0 | Log |
| 12 `hpfslope` | High-Pass Slope | - | 0.0 | 1.0 | 0.0 | Choice |
| 13 `measure` | Measure | - | 0.0 | 1.0 | 1.0 | Choice |
| 14 `reset` | Reset | - | 0.0 | 1.0 | 0.0 | Toggle |
| 15 `clearpeaks` | Clear Peaks | - | 0.0 | 1.0 | 0.0 | Toggle |
| 16 `limiter` | Limiter | - | 0.0 | 1.0 | 0.0 | Toggle |
| 17 `gain` | Gain | dB | -18.0 | 18.0 | 0.0 | Linear |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| SHORT TERM | LUFS | -60.0 | 0.0 |
| LONG TERM | LUFS | -60.0 | 0.0 |
| RANGE | LU | 0.0 | 30.0 |
| MOMENTARY | LUFS | -60.0 | 0.0 |
| TRUE PEAK | dBTP | -58.0 | 6.0 |
| LIMITER | dB | -24.0 | 0.0 |
| UNDERS | - | 0.0 | 999.0 |
| OVERS | - | 0.0 | 999.0 |
| TIMER | s | 0.0 | 86400.0 |
| TRIM | dB | -36.0 | 12.0 |

**Producer sweet-spot starting numbers**

| Context | Channels | Short Time | Short Max | Short Min |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 | 3.0 | -37.0 LUFS | -91.0 LUFS |
| 808/Bass | 0.0 | 3.0 | -37.0 LUFS | -91.0 LUFS |
| Acoustic | 0.0 | 3.0 | -37.0 LUFS | -91.0 LUFS |
| Master | 0.0 | 3.0 | -37.0 LUFS | -91.0 LUFS |

### BottomFeeder

- ParamID count: **21**, Meters: **3**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `input` | Input | dB | -12.0 | 12.0 | 0.0 | Linear |
| 1 `amp` | Amp | - | 0.0 | 1.0 | 0.0 | Choice |
| 2 `ditone` | DI Tone | - | 0.0 | 10.0 | 0.0 | Linear |
| 3 `dilevel` | DI Level | - | 0.0 | 10.0 | 5.0 | Linear |
| 4 `blend` | Blend | - | 0.0 | 10.0 | 3.0 | Linear |
| 5 `diflip` | DI Flip | - | 0.0 | 1.0 | 0.0 | Toggle |
| 6 `drivetype` | Drive Type | - | 0.0 | 3.0 | 0.0 | Choice |
| 7 `drivetone` | Drive Tone | - | 0.0 | 10.0 | 5.0 | Linear |
| 8 `drivegain` | Drive Gain | - | 0.0 | 10.0 | 0.0 | Linear |
| 9 `drivemix` | Drive Mix | - | 0.0 | 10.0 | 0.0 | Linear |
| 10 `voice` | Voice | - | 0.0 | 2.0 | 1.0 | Choice |
| 11 `gain` | Gain | - | 0.0 | 10.0 | 0.0 | Linear |
| 12 `bass` | Bass | - | 0.0 | 10.0 | 5.0 | Linear |
| 13 `mid` | Mid | - | 0.0 | 10.0 | 5.0 | Linear |
| 14 `himid` | Hi Mid | - | 0.0 | 10.0 | 5.0 | Linear |
| 15 `high` | High | - | 0.0 | 10.0 | 5.0 | Linear |
| 16 `cabtone` | Cab Tone | - | 0.0 | 100.0 | 50.0 | Linear |
| 17 `room` | Room | - | 0.0 | 100.0 | 0.0 | Linear |
| 18 `caboff` | Cab Off | - | 0.0 | 1.0 | 0.0 | Toggle |
| 19 `output` | Output | dB | -12.0 | 12.0 | 0.0 | Linear |
| 20 `clear` | Clear | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| INPUT | dBFS | -60.0 | 6.0 |
| OUTPUT | dBFS | -60.0 | 6.0 |
| CLIPS | - | 0.0 | 999.0 |

**Producer sweet-spot starting numbers**

| Context | Input | Amp | DI Tone | DI Level |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 dB | 0.0 | 0.0 | 5.0 |
| 808/Bass | 0.0 dB | 0.0 | 0.0 | 5.0 |
| Acoustic | 0.0 dB | 0.0 | 0.0 | 5.0 |
| Master | 0.0 dB | 0.0 | 0.0 | 5.0 |

### Detective

- ParamID count: **5**, Meters: **5**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `detect` | Detect | - | 0.0 | 1.0 | 0.0 | Toggle |
| 1 `spell` | Spell | - | 0.0 | 1.0 | 0.0 | Choice |
| 2 `edit` | Edit | - | 0.0 | 1.0 | 0.0 | Toggle |
| 3 `root` | Root | - | 0.0 | 11.0 | 0.0 | Choice |
| 4 `scale` | Scale | - | 0.0 | 1.0 | 0.0 | Choice |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| KEY | - | -1.0 | 47.0 |
| ALT 1 | - | -1.0 | 47.0 |
| ALT 2 | - | -1.0 | 47.0 |
| TUNING | Hz | 430.0 | 450.0 |
| STATE | - | 0.0 | 4.0 |

**Producer sweet-spot starting numbers**

| Context | Detect | Spell | Edit | Root |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 | 0.0 | 0.0 | 0.0 |
| 808/Bass | 0.0 | 0.0 | 0.0 | 0.0 |
| Acoustic | 0.0 | 0.0 | 0.0 | 0.0 |
| Master | 0.0 | 0.0 | 0.0 | 0.0 |

### HotWire

- ParamID count: **19**, Meters: **3**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `input` | Input | dB | -12.0 | 12.0 | 0.0 | Linear |
| 1 `amp` | Amp | - | 0.0 | 4.0 | 0.0 | Choice |
| 2 `channel` | Channel | - | 0.0 | 2.0 | 1.0 | Choice |
| 3 `focus` | Focus | - | 0.0 | 10.0 | 0.0 | Linear |
| 4 `gate` | Gate | dB | -60.0 | 0.0 | -60.0 | Linear |
| 5 `gatespeed` | Gate Speed | - | 0.0 | 10.0 | 5.0 | Linear |
| 6 `gain` | Gain | - | 0.0 | 10.0 | 0.0 | Linear |
| 7 `bass` | Bass | - | 0.0 | 10.0 | 5.0 | Linear |
| 8 `middle` | Middle | - | 0.0 | 10.0 | 5.0 | Linear |
| 9 `treble` | Treble | - | 0.0 | 10.0 | 5.0 | Linear |
| 10 `volume` | Volume | - | 0.0 | 10.0 | 5.0 | Linear |
| 11 `depth` | Depth | - | 0.0 | 10.0 | 0.0 | Linear |
| 12 `presence` | Presence | - | 0.0 | 10.0 | 3.0 | Linear |
| 13 `cabinet` | Cabinet | - | 0.0 | 5.0 | 4.0 | Choice |
| 14 `cabtone` | Cab Tone | - | 0.0 | 100.0 | 50.0 | Linear |
| 15 `room` | Room | - | 0.0 | 100.0 | 0.0 | Linear |
| 16 `caboff` | Cab Off | - | 0.0 | 1.0 | 0.0 | Toggle |
| 17 `output` | Output | dB | -12.0 | 12.0 | 0.0 | Linear |
| 18 `clear` | Clear | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| INPUT | dBFS | -60.0 | 6.0 |
| OUTPUT | dBFS | -60.0 | 6.0 |
| CLIPS | - | 0.0 | 999.0 |

**Producer sweet-spot starting numbers**

| Context | Input | Amp | Channel | Focus |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 dB | 0.0 | 1.0 | 0.0 |
| 808/Bass | 0.0 dB | 0.0 | 1.0 | 0.0 |
| Acoustic | 0.0 dB | 0.0 | 1.0 | 0.0 |
| Master | 0.0 dB | 0.0 | 1.0 | 0.0 |

### LiveWire

- ParamID count: **7**, Meters: **0**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `on` | On | - | 0.0 | 1.0 | 0.0 | Toggle |
| 1 `freq` | Freq | Hz | 20.0 | 21000.0 | 1000.0 | Log |
| 2 `quickfreq` | Quick Freq | - | 0.0 | 3.0 | 0.0 | Choice |
| 3 `gain` | Gain | dB | -120.0 | 0.0 | -20.0 | Linear |
| 4 `quickgain` | Quick Gain | - | 0.0 | 3.0 | 0.0 | Choice |
| 5 `send` | Send | - | 0.0 | 2.0 | 2.0 | Choice |
| 6 `flip` | Flip | - | 0.0 | 1.0 | 0.0 | Toggle |

**Producer sweet-spot starting numbers**

| Context | On | Freq | Quick Freq | Gain |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 | 120 Hz / 3 kHz / 10 kHz | 0.0 | -20.0 dB |
| 808/Bass | 0.0 | 40 Hz / 80 Hz / 2 kHz | 0.0 | -20.0 dB |
| Acoustic | 0.0 | 80 Hz / 1.2 kHz / 8 kHz | 0.0 | -20.0 dB |
| Master | 0.0 | 60 Hz / 300 Hz / 8 kHz | 0.0 | -20.0 dB |

### MadeMan

- ParamID count: **9**, Meters: **2**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `key` | Root | - | 0.0 | 11.0 | 0.0 | Choice |
| 1 `speed` | Speed | ms | 0.0 | 400.0 | 20.0 | Linear |
| 2 `transition` | Note Glide | ms | 0.0 | 400.0 | 60.0 | Linear |
| 3 `ratio` | Ratio | % | 0.0 | 100.0 | 0.0 | Linear |
| 4 `formant` | Formant | - | 0.0 | 1.0 | 0.0 | Choice |
| 5 `shift` | Shift | st | -12.0 | 12.0 | 0.0 | Linear |
| 6 `reference` | Reference A | Hz | 400.0 | 480.0 | 440.0 | Linear |
| 7 `minpitch` | Min Pitch | Hz | 50.0 | 500.0 | 70.0 | Log |
| 8 `maxpitch` | Max Pitch | Hz | 200.0 | 2000.0 | 1000.0 | Log |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| NOTE | - | -1.0 | 127.0 |
| PULL | cents | -100.0 | 100.0 |

**Producer sweet-spot starting numbers**

| Context | Root | Speed | Note Glide | Ratio |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 | 20.0 ms | 60.0 ms | 0.0 % |
| 808/Bass | 0.0 | 20.0 ms | 60.0 ms | 0.0 % |
| Acoustic | 0.0 | 20.0 ms | 60.0 ms | 0.0 % |
| Master | 0.0 | 20.0 ms | 60.0 ms | 0.0 % |

### Promotion

- ParamID count: **5**, Meters: **0**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `entry` | Set By | - | 0.0 | 1.0 | 0.0 | Choice |
| 1 `semitones` | Semitones | - | 0.0 | 24.0 | 12.0 | Choice |
| 2 `cents` | Cents | cents | 0.0 | 99.0 | 0.0 | Linear |
| 3 `fromhz` | From | Hz | 20.0 | 20000.0 | 440.0 | Log |
| 4 `tohz` | To | Hz | 20.0 | 20000.0 | 440.0 | Log |

**Producer sweet-spot starting numbers**

| Context | Set By | Semitones | Cents | From |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 | 12.0 | 0.0 cents | 440.0 Hz |
| 808/Bass | 0.0 | 12.0 | 0.0 cents | 440.0 Hz |
| Acoustic | 0.0 | 12.0 | 0.0 cents | 440.0 Hz |
| Master | 0.0 | 12.0 | 0.0 cents | 440.0 Hz |

### Racket

- ParamID count: **59**, Meters: **0**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `input` | Input | - | 0.0 | 2.0 | 0.0 | Choice |
| 1 `ingain` | Input Gain | dB | -18.0 | 18.0 | 0.0 | Linear |
| 2 `dstone` | Hard Clip Tone | Hz | 700.0 | 10000.0 | 3900.0 | Log |
| 3 `hvlow` | Heavy Low | dB | -12.0 | 18.0 | 2.4 | Linear |
| 4 `hvhigh` | Heavy High | dB | -30.0 | 0.0 | -12.0 | Linear |
| 5 `hvmidfreq` | Heavy Mid Freq | Hz | 250.0 | 1500.0 | 400.0 | Log |
| 6 `hvmidgain` | Heavy Mid Gain | dB | -36.0 | 12.0 | -6.0 | Linear |
| 7 `flrate` | Flange Rate | Hz | 0.0 | 20.0 | 0.2 | Linear |
| 8 `fldelay` | Flange Delay | ms | 1.5 | 10.0 | 3.0 | Linear |
| 9 `vtrate` | Vib Trem Rate | Hz | 1.0 | 20.0 | 8.0 | Linear |
| 10 `pnrate` | Auto Pan Rate | Hz | 0.1 | 20.0 | 8.0 | Log |
| 11 `phdepth` | Phase Depth | - | 0.0 | 0.8 | 0.0 | Linear |
| 12 `phrate` | Phase Rate | Hz | 0.0 | 20.0 | 1.0 | Linear |
| 13 `oconepan` | One Down Pan | deg | -45.0 | 45.0 | 22.5 | Linear |
| 14 `octwopan` | Two Down Pan | deg | -45.0 | 45.0 | -22.5 | Linear |
| 15 `whmode` | Wah Mode | - | 0.0 | 1.0 | 0.0 | Choice |
| 16 `chdepth` | Chorus Depth | % | 1.0 | 100.0 | 10.0 | Linear |
| 17 `chrate` | Chorus Rate | Hz | 0.1 | 10.0 | 0.77 | Linear |
| 18 `thdetune` | Thicken Detune | cents | 1.0 | 25.0 | 8.0 | Linear |
| 19 `thdelay` | Thicken Delay | ms | 12.0 | 100.0 | 12.0 | Linear |
| 20 `prlow` | Pitch Ride Low | st | -12.0 | 12.0 | -12.0 | Linear |
| 21 `prhigh` | Pitch Ride High | st | -12.0 | 12.0 | 12.0 | Linear |
| 22 `brlow` | Bass Ride Low | st | -12.0 | 12.0 | -12.0 | Linear |
| 23 `brhigh` | Bass Ride High | st | -12.0 | 12.0 | 12.0 | Linear |
| 24 `ectime` | Echo Time | s | 0.01 | 2.0 | 0.5 | Log |
| 25 `ecfeedback` | Echo Feedback | - | 0.0 | 10.0 | 5.0 | Linear |
| 26 `echighcut` | Echo High Cut | kHz | 0.1 | 7.0 | 7.0 | Log |
| 27 `ecstereo` | Echo Stereo | - | 0.0 | 10.0 | 10.0 | Linear |
| 28 `fetime` | Flip Echo Time | s | 0.01 | 1.0 | 0.5 | Log |
| 29 `fepitch` | Flip Echo Pitch | cents | -1200.0 | 1200.0 | 0.0 | Linear |
| 30 `fereverse` | Reverse | - | 0.0 | 1.0 | 1.0 | Toggle |
| 31 `rmpre` | Room Pre-Delay | ms | 11.0 | 160.0 | 80.0 | Linear |
| 32 `rmtime` | Room Time | s | 0.2 | 10.0 | 1.4 | Log |
| 33 `rmtone` | Room Tone | - | 0.1 | 2.0 | 0.6 | Linear |
| 34 `sptime` | Spring Time | s | 0.2 | 10.0 | 3.6 | Log |
| 35 `sppre` | Spring Pre-Delay | ms | 20.0 | 170.0 | 20.0 | Linear |
| 36 `sqattack` | Squeeze Attack | ms | 1.0 | 50.0 | 4.99 | Linear |
| 37 `sqrelease` | Squeeze Release | ms | 50.0 | 2000.0 | 752.0 | Log |
| 38 `slattack` | Slam Attack | ms | 0.0 | 50.0 | 5.0 | Linear |
| 39 `sloutput` | Slam Output | dB | -30.0 | 0.0 | 0.0 | Linear |
| 40 `gtthreshold` | Gate Threshold | dB | -96.0 | 0.0 | -50.0 | Linear |
| 41 `gtattack` | Gate Attack | ms | 0.01 | 1000.0 | 0.05 | Log |
| 42 `gtrelease` | Gate Release | ms | 1.0 | 10000.0 | 100.0 | Log |
| 43 `gthold` | Gate Hold | ms | 0.01 | 5000.0 | 0.2 | Log |
| 44 `cugate` | Clean Up Gate | dB | -96.0 | 0.0 | -60.0 | Linear |
| 45 `tslow` | Stack Low | dB | -18.0 | 18.0 | 0.0 | Linear |
| 46 `tsmid` | Stack Mid | dB | -18.0 | 18.0 | 0.0 | Linear |
| 47 `tshigh` | Stack High | dB | -18.0 | 18.0 | 0.0 | Linear |
| 48 `tslowcut` | Stack Low Cut | Hz | 16.0 | 310.0 | 40.0 | Log |
| 49 `tshighcut` | Stack High Cut | Hz | 4000.0 | 18000.0 | 14000.0 | Log |
| 50 `eq125` | Graphic 125 Hz | dB | -12.0 | 12.0 | 0.0 | Linear |
| 51 `eq250` | Graphic 250 Hz | dB | -12.0 | 12.0 | 0.0 | Linear |
| 52 `eq500` | Graphic 500 Hz | dB | -12.0 | 12.0 | 0.0 | Linear |
| 53 `eq1k` | Graphic 1 kHz | dB | -12.0 | 12.0 | 0.0 | Linear |
| 54 `eq2k` | Graphic 2 kHz | dB | -12.0 | 12.0 | 0.0 | Linear |
| 55 `eq4k` | Graphic 4 kHz | dB | -12.0 | 12.0 | 0.0 | Linear |
| 56 `vlscale` | Volume Scale | - | 0.0 | 1.0 | 0.0 | Choice |
| 57 `vlmin` | Volume Lowest | dB | -144.0 | 0.0 | -24.0 | Linear |
| 58 `vlmax` | Volume Highest | dB | -144.0 | 12.0 | 0.0 | Linear |

**Producer sweet-spot starting numbers**

| Context | Input | Input Gain | Hard Clip Tone | Heavy Low |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 | 0.0 dB | 3900.0 Hz | 2.4 dB |
| 808/Bass | 0.0 | 0.0 dB | 3900.0 Hz | 2.4 dB |
| Acoustic | 0.0 | 0.0 dB | 3900.0 Hz | 2.4 dB |
| Master | 0.0 | 0.0 dB | 3900.0 Hz | 2.4 dB |

### Snitch

- ParamID count: **1**, Meters: **4**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `reference` | Reference A | cents | -6.0 | 6.0 | 0.0 | Linear |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| NOTE | - | -1.0 | 127.0 |
| CENTS | cents | -50.0 | 50.0 |
| FREQUENCY | Hz | 0.0 | 2000.0 |
| STANDING | - | -1.0 | 1.0 |

**Producer sweet-spot starting numbers**

| Context | Reference A |
|:--------|:-----|
| Vocals | 0.0 cents |
| 808/Bass | 0.0 cents |
| Acoustic | 0.0 cents |
| Master | 0.0 cents |

### Stakeout

- ParamID count: **13**, Meters: **8**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `resolution` | LF Resolution | - | 0.0 | 2.0 | 0.0 | Choice |
| 1 `mode` | Mode | - | 0.0 | 1.0 | 0.0 | Choice |
| 2 `response` | Response | s | 0.05 | 5.0 | 0.5 | Log |
| 3 `channels` | Channels | - | 0.0 | 1.0 | 0.0 | Choice |
| 4 `weighting` | Weighting | - | 0.0 | 3.0 | 0.0 | Choice |
| 5 `freeze` | Freeze | - | 0.0 | 1.0 | 0.0 | Toggle |
| 6 `showmax` | Max Line | - | 0.0 | 1.0 | 1.0 | Toggle |
| 7 `clearmax` | Clear Max | - | 0.0 | 1.0 | 0.0 | Toggle |
| 8 `metermode` | Sum Meter | - | 0.0 | 1.0 | 0.0 | Choice |
| 9 `holdl` | Reset Hold L | - | 0.0 | 1.0 | 0.0 | Toggle |
| 10 `holdr` | Reset Hold R | - | 0.0 | 1.0 | 0.0 | Toggle |
| 11 `holdsum` | Reset Hold Sum | - | 0.0 | 1.0 | 0.0 | Toggle |
| 12 `clearclips` | Clear Clips | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| PEAK L | dBFS | -60.0 | 6.0 |
| PEAK R | dBFS | -60.0 | 6.0 |
| SUM | dB | -60.0 | 6.0 |
| HOLD L | dBFS | -60.0 | 6.0 |
| HOLD R | dBFS | -60.0 | 6.0 |
| HOLD SUM | dB | -60.0 | 6.0 |
| CLIP L | - | 0.0 | 1.0 |
| CLIP R | - | 0.0 | 1.0 |

**Producer sweet-spot starting numbers**

| Context | LF Resolution | Mode | Response | Channels |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 | 0.0 | 0.5 s | 0.0 |
| 808/Bass | 0.0 | 0.0 | 0.5 s | 0.0 |
| Acoustic | 0.0 | 0.0 | 0.5 s | 0.0 |
| Master | 0.0 | 0.0 | 0.5 s | 0.0 |

### Torch

- ParamID count: **15**, Meters: **0**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `amp` | Amp | - | 0.0 | 1.0 | 1.0 | Toggle |
| 1 `drive` | Drive | - | 0.0 | 10.0 | 0.0 | Linear |
| 2 `bass` | Bass | - | 0.0 | 10.0 | 5.0 | Linear |
| 3 `mid` | Mid | - | 0.0 | 10.0 | 5.0 | Linear |
| 4 `treble` | Treble | - | 0.0 | 10.0 | 5.0 | Linear |
| 5 `presence` | Presence | - | 0.0 | 10.0 | 5.0 | Linear |
| 6 `master` | Master | - | 0.0 | 10.0 | 5.0 | Linear |
| 7 `input` | Input | dB | -12.0 | 12.0 | 0.0 | Linear |
| 8 `output` | Output | dB | -12.0 | 12.0 | 0.0 | Linear |
| 9 `vola` | Volume A | - | 0.0 | 10.0 | 5.0 | Linear |
| 10 `pana` | Pan A | - | -100.0 | 100.0 | 0.0 | Linear |
| 11 `volb` | Volume B | - | 0.0 | 10.0 | 0.0 | Linear |
| 12 `panb` | Pan B | - | -100.0 | 100.0 | 0.0 | Linear |
| 13 `phaseb` | Phase B | - | 0.0 | 1.0 | 0.0 | Toggle |
| 14 `routing` | Routing | - | 0.0 | 1.0 | 0.0 | Choice |

**Producer sweet-spot starting numbers**

| Context | Amp | Drive | Bass | Mid |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 1.0 | 0.0 | 5.0 | 5.0 |
| 808/Bass | 1.0 | 0.0 | 5.0 | 5.0 |
| Acoustic | 1.0 | 0.0 | 5.0 | 5.0 |
| Master | 1.0 | 0.0 | 5.0 | 5.0 |

### Wiseguys

- ParamID count: **8**, Meters: **0**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `directon` | Direct On | - | 0.0 | 1.0 | 1.0 | Toggle |
| 1 `directgain` | Direct Gain | dB | -24.0 | 0.0 | 0.0 | Linear |
| 2 `directdelay` | Direct Delay | ms | 0.0 | 100.0 | 0.0 | Linear |
| 3 `animate` | Animate | ms | 0.0 | 100.0 | 0.0 | Linear |
| 4 `link` | Link | - | 0.0 | 7.0 | 0.0 | Choice |
| 5 `mode` | Mode | - | 0.0 | 6.0 | 0.0 | Choice |
| 6 `minpitch` | Min Pitch | Hz | 30.0 | 1000.0 | 50.0 | Log |
| 7 `maxpitch` | Max Pitch | Hz | 100.0 | 4000.0 | 1000.0 | Log |

**Producer sweet-spot starting numbers**

| Context | Direct On | Direct Gain | Direct Delay | Animate |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 1.0 | 0.0 dB | 0.0 ms | 0.0 ms |
| 808/Bass | 1.0 | 0.0 dB | 0.0 ms | 0.0 ms |
| Acoustic | 1.0 | 0.0 dB | 0.0 ms | 0.0 ms |
| Master | 1.0 | 0.0 dB | 0.0 ms | 0.0 ms |

### Witness

- ParamID count: **3**, Meters: **6**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `headroom` | Headroom | dB | 4.0 | 26.0 | 18.0 | Linear |
| 1 `displaydelay` | Display Delay | ms | 0.0 | 1000.0 | 0.0 | Linear |
| 2 `clear` | Clear | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| VU L | VU | -40.0 | 6.0 |
| VU R | VU | -40.0 | 6.0 |
| CLIP L | - | 0.0 | 1.0 |
| CLIP R | - | 0.0 | 1.0 |
| PEAK L | dBFS | -60.0 | 0.0 |
| PEAK R | dBFS | -60.0 | 0.0 |

**Producer sweet-spot starting numbers**

| Context | Headroom | Display Delay | Clear |
|:--------|:-----|:-----|:-----|
| Vocals | 18.0 dB | 0.0 ms | 0.0 |
| 808/Bass | 18.0 dB | 0.0 ms | 0.0 |
| Acoustic | 18.0 dB | 0.0 ms | 0.0 |
| Master | 18.0 dB | 0.0 ms | 0.0 |

## Tone - EQs / Preamps / Color

### Bass

- ParamID count: **30**, Meters: **5**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `range` | Range | Hz | 20.0 | 120.0 | 80.0 | Linear |
| 1 `lowair` | New Octave | dB | -60.0 | 12.0 | -60.0 | Linear |
| 2 `lo` | Lows | dB | -60.0 | 12.0 | -60.0 | Linear |
| 3 `direct` | Direct | dB | -60.0 | 0.0 | 0.0 | Linear |
| 4 `output` | Output | dB | -60.0 | 0.0 | 0.0 | Linear |
| 5 `trim` | Trim | dB | -12.0 | 12.0 | 0.0 | Linear |
| 6 `align` | Line Up | - | 0.0 | 1.0 | 0.0 | Toggle |
| 7 `rangemin` | Lowest | Hz | 20.0 | 120.0 | 20.0 | Linear |
| 8 `rangemax` | Highest | Hz | 40.0 | 240.0 | 150.0 | Linear |
| 9 `sub1on` | Octave Down | - | 0.0 | 1.0 | 1.0 | Toggle |
| 10 `sub1` | Octave Down Level | dB | -60.0 | 12.0 | -3.0 | Linear |
| 11 `sub2on` | Two Down | - | 0.0 | 1.0 | 0.0 | Toggle |
| 12 `sub2` | Two Down Level | dB | -60.0 | 12.0 | 0.0 | Linear |
| 13 `drive` | Drive | % | 0.0 | 100.0 | 0.0 | Linear |
| 14 `dynamics` | Follow | % | 0.0 | 100.0 | 50.0 | Linear |
| 15 `monosub` | Sub In Middle | - | 0.0 | 1.0 | 1.0 | Choice |
| 16 `mix` | Mix | % | 0.0 | 100.0 | 0.0 | Linear |
| 17 `frequency` | Frequency | Hz | 32.0 | 256.0 | 90.0 | Log |
| 18 `input` | Input | dB | -60.0 | 0.0 | 0.0 | Linear |
| 19 `original` | Real Bass | dB | -60.0 | 12.0 | 0.0 | Linear |
| 20 `harmonics` | Overtones | dB | -60.0 | 12.0 | -60.0 | Linear |
| 21 `highpass` | High-Pass | - | 0.0 | 2.0 | 0.0 | Choice |
| 22 `decay` | Decay | dB | -24.0 | -9.0 | -15.0 | Linear |
| 23 `ratio` | Ratio | :1 | 1.0 | 4.0 | 1.0 | Linear |
| 24 `response` | Speed | ms | 1.0 | 200.0 | 20.0 | Log |
| 25 `monitor` | Monitor | - | 0.0 | 2.0 | 0.0 | Choice |
| 26 `reset` | Reset | - | 0.0 | 1.0 | 0.0 | Toggle |
| 27 `originalin` | Real Bass | - | 0.0 | 1.0 | 1.0 | Toggle |
| 28 `intensity` | Amount | dB | -24.0 | 12.0 | -24.0 | Linear |
| 29 `gain` | Gain | dB | -60.0 | 0.0 | 0.0 | Linear |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| OUTPUT | dBFS | -50.0 | 0.0 |
| SUB | dBFS | -60.0 | 0.0 |
| OUTPUT | dBFS | -60.0 | 3.0 |
| PEAK | dBFS | -40.0 | 6.0 |
| OUTPUT | dBFS | -60.0 | 3.0 |

**Producer sweet-spot starting numbers**

| Context | Range | New Octave | Lows | Direct |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 80.0 Hz | -60.0 dB | -60.0 dB | 0.0 dB |
| 808/Bass | 80.0 Hz | -60.0 dB | -60.0 dB | 0.0 dB |
| Acoustic | 80.0 Hz | -60.0 dB | -60.0 dB | 0.0 dB |
| Master | 80.0 Hz | -60.0 dB | -60.0 dB | 0.0 dB |

### Chairman

- ParamID count: **18**, Meters: **2**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `source` | Source | - | 0.0 | 1.0 | 0.0 | Choice |
| 1 `preamp` | Preamp | - | 0.0 | 5.0 | 1.0 | Choice |
| 2 `input` | Input | dB | -18.0 | 18.0 | 0.0 | Linear |
| 3 `high` | High | - | 0.0 | 7.0 | 4.0 | Choice |
| 4 `midgain` | Mid Gain | dB | 0.0 | 15.0 | 0.0 | Linear |
| 5 `midfreq` | Mid Freq | - | 0.0 | 7.0 | 3.0 | Choice |
| 6 `midmode` | Mid Style | - | 0.0 | 1.0 | 0.0 | Choice |
| 7 `lowfreq` | Low Freq | - | 0.0 | 4.0 | 0.0 | Choice |
| 8 `lowgain` | Low Gain | dB | 0.0 | 15.0 | 0.0 | Linear |
| 9 `lowcut` | Low Cut | - | 0.0 | 5.0 | 0.0 | Choice |
| 10 `eqin` | EQ | - | 0.0 | 1.0 | 1.0 | Toggle |
| 11 `analog` | Hum | - | 0.0 | 2.0 | 0.0 | Choice |
| 12 `noise` | Hiss | - | 0.0 | 1.0 | 0.0 | Choice |
| 13 `phase` | Phase | - | 0.0 | 1.0 | 0.0 | Toggle |
| 14 `output` | Output | dB | -18.0 | 18.0 | 0.0 | Linear |
| 15 `trim` | Trim | - | 0.0 | 1.0 | 0.0 | Toggle |
| 16 `meter` | Meter | - | 0.0 | 1.0 | 1.0 | Choice |
| 17 `vucal` | VU Zero | dB | 8.0 | 24.0 | 18.0 | Linear |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| INPUT | VU | -20.0 | 3.0 |
| OUTPUT | VU | -20.0 | 3.0 |

**Producer sweet-spot starting numbers**

| Context | Source | Preamp | Input | High |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 | 1.0 | 0.0 dB | 4.0 |
| 808/Bass | 0.0 | 1.0 | 0.0 dB | 4.0 |
| Acoustic | 0.0 | 1.0 | 0.0 dB | 4.0 |
| Master | 0.0 | 1.0 | 0.0 dB | 4.0 |

### Clone

- ParamID count: **8**, Meters: **8**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `headroom` | Headroom | dB | 0.0 | 30.0 | 14.0 | Linear |
| 1 `sendout` | Send Out | - | 0.0 | 13.0 | 0.0 | Choice |
| 2 `returnin` | Return In | - | 0.0 | 15.0 | 0.0 | Choice |
| 3 `clear` | Clear Clips | - | 0.0 | 1.0 | 0.0 | Toggle |
| 4 `transmit` | Transmit | - | 0.0 | 1.0 | 0.0 | Toggle |
| 5 `mode` | Mode | - | 0.0 | 2.0 | 1.0 | Choice |
| 6 `gain` | Gain | dB | -48.0 | 12.0 | 0.0 | Linear |
| 7 `scale` | Scale | - | 0.0 | 1.0 | 0.0 | Choice |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| SEND | dBFS | -60.0 | 0.0 |
| RETURN | dBFS | -60.0 | 0.0 |
| CLIP SEND | - | 0.0 | 1.0 |
| CLIP RETURN | - | 0.0 | 1.0 |
| LOOP | ms | 0.0 | 170.0 |
| RECEIVING | - | 0.0 | 1.0 |
| TRIM | dB | 0.0 | 48.0 |
| RECEIVING | - | 0.0 | 1.0 |

**Producer sweet-spot starting numbers**

| Context | Headroom | Send Out | Return In | Clear Clips |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 14.0 dB | 0.0 | 0.0 | 0.0 |
| 808/Bass | 14.0 dB | 0.0 | 0.0 | 0.0 |
| Acoustic | 14.0 dB | 0.0 | 0.0 | 0.0 |
| Master | 14.0 dB | 0.0 | 0.0 | 0.0 |

### ConsoleEqs

- ParamID count: **27**, Meters: **3**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `lowcut` | Low Cut | Hz | 0.0 | 7.0 | 0.0 | Choice |
| 1 `lowfreq` | Lows At | Hz | 0.0 | 5.0 | 2.0 | Choice |
| 2 `lowgain` | Lows | dB | -18.0 | 18.0 | 0.0 | Linear |
| 3 `midfreq` | Middle At | Hz | 0.0 | 9.0 | 4.0 | Choice |
| 4 `midgain` | Middle | dB | -18.0 | 18.0 | 0.0 | Linear |
| 5 `highfreq` | Highs At | Hz | 0.0 | 2.0 | 2.0 | Choice |
| 6 `highgain` | Highs | dB | -18.0 | 18.0 | 0.0 | Linear |
| 7 `eqin` | EQ | - | 0.0 | 1.0 | 1.0 | Toggle |
| 8 `phase` | Flip | - | 0.0 | 1.0 | 0.0 | Toggle |
| 9 `output` | Output | dB | -18.0 | 18.0 | 0.0 | Linear |
| 10 `vintage` | Vintage | - | 0.0 | 1.0 | 0.0 | Toggle |
| 11 `clear` | Clear | - | 0.0 | 1.0 | 0.0 | Toggle |
| 12 `highpass` | High-Pass | Hz | 0.0 | 5.0 | 0.0 | Choice |
| 13 `lowpass` | Low-Pass | Hz | 0.0 | 5.0 | 0.0 | Choice |
| 14 `lowbell` | Lows Shape | - | 0.0 | 1.0 | 0.0 | Toggle |
| 15 `lomidfreq` | Low Mids At | Hz | 0.0 | 10.0 | 4.0 | Choice |
| 16 `lomidgain` | Low Mids | dB | -18.0 | 18.0 | 0.0 | Linear |
| 17 `lomidtight` | Low Mids Width | - | 0.0 | 1.0 | 0.0 | Toggle |
| 18 `himidfreq` | High Mids At | Hz | 0.0 | 9.0 | 5.0 | Choice |
| 19 `himidgain` | High Mids | dB | -18.0 | 18.0 | 0.0 | Linear |
| 20 `himidtight` | High Mids Width | - | 0.0 | 1.0 | 0.0 | Toggle |
| 21 `highbell` | Highs Shape | - | 0.0 | 1.0 | 0.0 | Toggle |
| 22 `lowpeak` | Low Peak | /10 | 0.0 | 10.0 | 0.0 | Linear |
| 23 `dipfreq` | Dip At | Hz | 0.0 | 10.0 | 4.0 | Choice |
| 24 `dip` | Dip | /10 | 0.0 | 10.0 | 0.0 | Linear |
| 25 `highpeak` | High Peak | /10 | 0.0 | 10.0 | 0.0 | Linear |
| 26 `hum` | Hum | - | 0.0 | 2.0 | 0.0 | Choice |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| PEAK | dBFS | -60.0 | 6.0 |
| TO TOP | dB | -24.0 | 60.0 |
| CLIPS | - | 0.0 | 999.0 |

**Producer sweet-spot starting numbers**

| Context | Low Cut | Lows At | Lows | Middle At |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 Hz | 120 Hz / 3 kHz / 10 kHz | 0.0 dB | 120 Hz / 3 kHz / 10 kHz |
| 808/Bass | 0.0 Hz | 40 Hz / 80 Hz / 2 kHz | 0.0 dB | 40 Hz / 80 Hz / 2 kHz |
| Acoustic | 0.0 Hz | 80 Hz / 1.2 kHz / 8 kHz | 0.0 dB | 80 Hz / 1.2 kHz / 8 kHz |
| Master | 0.0 Hz | 60 Hz / 300 Hz / 8 kHz | 0.0 dB | 60 Hz / 300 Hz / 8 kHz |

### Cutthroat

- ParamID count: **3**, Meters: **0**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `link` | Link | - | 0.0 | 1.0 | 1.0 | Toggle |
| 1 `filter` | Filter | /10 | 0.0 | 10.0 | 10.0 | Linear |
| 2 `resonance` | Resonance | - | 0.0 | 3.0 | 0.0 | Choice |

**Producer sweet-spot starting numbers**

| Context | Link | Filter | Resonance |
|:--------|:-----|:-----|:-----|
| Vocals | 1.0 | 10.0 /10 | 0.0 |
| 808/Bass | 1.0 | 10.0 /10 | 0.0 |
| Acoustic | 1.0 | 10.0 /10 | 0.0 |
| Master | 1.0 | 10.0 /10 | 0.0 |

### DoubleCross

- ParamID count: **17**, Meters: **0**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `kind` | Kind | - | 0.0 | 2.0 | 0.0 | Choice |
| 1 `input` | Input | dB | -24.0 | 0.0 | 0.0 | Linear |
| 2 `width` | Width | - | 0.0 | 1.0 | 1.0 | Linear |
| 3 `rotation` | Aim | deg | -45.0 | 45.0 | 0.0 | Linear |
| 4 `polarityl` | Polarity L | - | 0.0 | 1.0 | 0.0 | Toggle |
| 5 `polarityr` | Polarity R | - | 0.0 | 1.0 | 0.0 | Toggle |
| 6 `swap` | Swap | - | 0.0 | 1.0 | 0.0 | Toggle |
| 7 `spread` | Spread | - | 0.0 | 1.2 | 0.0 | Linear |
| 8 `freq` | Freq | Hz | 32.0 | 16000.0 | 200.0 | Log |
| 9 `lfspread` | Bass Spread | - | 0.0 | 2.0 | 0.0 | Linear |
| 10 `sweeps` | Combs | - | 2.0 | 22.0 | 8.0 | Linear |
| 11 `fcenter` | Sweep Focus | Hz | 100.0 | 12000.0 | 2600.0 | Log |
| 12 `fdensity` | Sweep Spacing | - | -1.0 | 1.0 | 0.0 | Linear |
| 13 `tweak` | Fine Shift | - | -1.0 | 1.0 | 0.0 | Linear |
| 14 `shape` | Curve | - | 0.0 | 1.25 | 0.15 | Linear |
| 15 `metermode` | Meter | - | 0.0 | 1.0 | 0.0 | Choice |
| 16 `reset` | Reset | - | 0.0 | 1.0 | 0.0 | Toggle |

**Producer sweet-spot starting numbers**

| Context | Kind | Input | Width | Aim |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 | 0.0 dB | 1.0 | 0.0 deg |
| 808/Bass | 0.0 | 0.0 dB | 1.0 | 0.0 deg |
| Acoustic | 0.0 | 0.0 dB | 1.0 | 0.0 deg |
| Master | 0.0 | 0.0 dB | 1.0 | 0.0 deg |

### GoldChain

- ParamID count: **5**, Meters: **0**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `input` | Input | dB | -18.0 | 18.0 | 0.0 | Linear |
| 1 `tone` | Tone | % | 0.0 | 100.0 | 0.0 | Linear |
| 2 `link` | Link | - | 0.0 | 1.0 | 1.0 | Toggle |
| 3 `output` | Output | dB | -18.0 | 18.0 | 0.0 | Linear |
| 4 `analog` | Hum | - | 0.0 | 1.0 | 0.0 | Toggle |

**Producer sweet-spot starting numbers**

| Context | Input | Tone | Link | Output |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 dB | 0.0 % | 1.0 | 0.0 dB |
| 808/Bass | 0.0 dB | 0.0 % | 1.0 | 0.0 dB |
| Acoustic | 0.0 dB | 0.0 % | 1.0 | 0.0 dB |
| Master | 0.0 dB | 0.0 % | 1.0 | -0.3 dB |

### HeavyHitter

- ParamID count: **6**, Meters: **2**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `sensitivity` | Sensitivity | dB | -18.0 | 18.0 | 0.0 | Linear |
| 1 `thump` | Thump | dB | -12.0 | 12.0 | 0.0 | Linear |
| 2 `treble` | Treble | dB | -12.0 | 12.0 | 0.0 | Linear |
| 3 `snap` | Snap | - | 0.0 | 100.0 | 0.0 | Linear |
| 4 `output` | Output | dB | -18.0 | 18.0 | 0.0 | Linear |
| 5 `meter` | Meter | - | 0.0 | 1.0 | 1.0 | Choice |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| LEVEL | dBFS | -24.0 | 0.0 |
| INPUT | dBFS | -24.0 | 0.0 |

**Producer sweet-spot starting numbers**

| Context | Sensitivity | Thump | Treble | Snap |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 dB | 0.0 dB | 0.0 dB | 0.0 |
| 808/Bass | 0.0 dB | 0.0 dB | 0.0 dB | 0.0 |
| Acoustic | 0.0 dB | 0.0 dB | 0.0 dB | 0.0 |
| Master | 0.0 dB | 0.0 dB | 0.0 dB | 0.0 |

### HighRoller

- ParamID count: **8**, Meters: **5**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `cross1` | Crossover 1 | Hz | 20.0 | 18000.0 | 90.0 | Log |
| 1 `cross2` | Crossover 2 | Hz | 20.0 | 18000.0 | 500.0 | Log |
| 2 `cross3` | Crossover 3 | Hz | 20.0 | 18000.0 | 2594.0 | Log |
| 3 `cross4` | Crossover 4 | Hz | 20.0 | 18000.0 | 9310.0 | Log |
| 4 `input` | Input | dB | -18.0 | 18.0 | 0.0 | Linear |
| 5 `output` | Output | dB | -18.0 | 18.0 | 0.0 | Linear |
| 6 `direct` | Dry | dB | -45.0 | 0.0 | 0.0 | Linear |
| 7 `punch` | Snap | - | 0.0 | 5.0 | 0.0 | Linear |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| LOW | dB | 0.0 | 48.0 |
| LOW MID | dB | 0.0 | 48.0 |
| MID | dB | 0.0 | 48.0 |
| HIGH MID | dB | 0.0 | 48.0 |
| HIGH | dB | 0.0 | 48.0 |

**Producer sweet-spot starting numbers**

| Context | Crossover 1 | Crossover 2 | Crossover 3 | Crossover 4 |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 90.0 Hz | 500.0 Hz | 2594.0 Hz | 9310.0 Hz |
| 808/Bass | 90.0 Hz | 500.0 Hz | 2594.0 Hz | 9310.0 Hz |
| Acoustic | 90.0 Hz | 500.0 Hz | 2594.0 Hz | 9310.0 Hz |
| Master | 90.0 Hz | 500.0 Hz | 2594.0 Hz | 9310.0 Hz |

### Hothead

- ParamID count: **1**, Meters: **0**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `drive` | Drive | - | 0.0 | 10.0 | 0.0 | Linear |

**Producer sweet-spot starting numbers**

| Context | Drive |
|:--------|:-----|
| Vocals | 0.0 |
| 808/Bass | 0.0 |
| Acoustic | 0.0 |
| Master | 0.0 |

### IirEqs

- ParamID count: **12**, Meters: **2**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `link` | Link | - | 0.0 | 1.0 | 1.0 | Toggle |
| 1 `inputl` | Input L | dB | -60.0 | 0.0 | 0.0 | Linear |
| 2 `inputr` | Input R | dB | -60.0 | 0.0 | 0.0 | Linear |
| 3 `phasel` | Phase L | - | 0.0 | 1.0 | 0.0 | Toggle |
| 4 `phaser` | Phase R | - | 0.0 | 1.0 | 0.0 | Toggle |
| 5 `outputl` | Output L | dB | -24.0 | 12.0 | 0.0 | Linear |
| 6 `outputr` | Output R | dB | -24.0 | 12.0 | 0.0 | Linear |
| 7 `trim` | Trim | - | 0.0 | 1.0 | 0.0 | Toggle |
| 8 `gainl` | Gain L | dB | -12.0 | 12.0 | 0.0 | Linear |
| 9 `gainr` | Gain R | dB | -12.0 | 12.0 | 0.0 | Linear |
| 10 `spectrum` | Spectrum | - | 0.0 | 1.0 | 1.0 | Toggle |
| 11 `output` | Output | dB | -60.0 | 12.0 | 0.0 | Linear |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| OUT L | dBFS | -60.0 | 3.0 |
| OUT R | dBFS | -60.0 | 3.0 |

**Producer sweet-spot starting numbers**

| Context | Link | Input L | Input R | Phase L |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 1.0 | 0.0 dB | 0.0 dB | 0.0 |
| 808/Bass | 1.0 | 0.0 dB | 0.0 dB | 0.0 |
| Acoustic | 1.0 | 0.0 dB | 0.0 dB | 0.0 |
| Master | 1.0 | 0.0 dB | 0.0 dB | 0.0 |

### InsideMan

- ParamID count: **16**, Meters: **3**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `gateon` | Gate On | - | 0.0 | 1.0 | 0.0 | Toggle |
| 1 `gatemode` | Gate Mode | - | 0.0 | 1.0 | 0.0 | Choice |
| 2 `gatethreshold` | Gate Threshold | dB | -80.0 | 18.0 | -40.0 | Linear |
| 3 `floor` | Floor | dB | -80.0 | 0.0 | -80.0 | Linear |
| 4 `gaterelease` | Gate Release | ms | 10.0 | 5000.0 | 250.0 | Log |
| 5 `compon` | Comp On | - | 0.0 | 1.0 | 0.0 | Toggle |
| 6 `comptype` | Comp Type | - | 0.0 | 1.0 | 0.0 | Choice |
| 7 `compthreshold` | Comp Threshold | dB | -60.0 | 18.0 | 0.0 | Linear |
| 8 `ratio` | Ratio | :1 | 0.5 | 50.0 | 3.0 | Log |
| 9 `attack` | Attack | ms | 0.01 | 500.0 | 16.0 | Log |
| 10 `release` | Release | ms | 5.0 | 5000.0 | 160.0 | Log |
| 11 `arc` | Auto Rel | - | 0.0 | 1.0 | 1.0 | Toggle |
| 12 `order` | Order | - | 0.0 | 1.0 | 0.0 | Choice |
| 13 `phase` | Phase | - | 0.0 | 1.0 | 0.0 | Toggle |
| 14 `output` | Output | dB | -30.0 | 30.0 | 0.0 | Linear |
| 15 `rotate` | Place | deg | -45.0 | 45.0 | 0.0 | Linear |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| GATE | dB | -80.0 | 0.0 |
| COMP | dB | -40.0 | 0.0 |
| OUTPUT | dBFS | -60.0 | 3.0 |

**Producer sweet-spot starting numbers**

| Context | Gate On | Gate Mode | Gate Threshold | Floor |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 | 0.0 | -18 dB | -80.0 dB |
| 808/Bass | 0.0 | 0.0 | -14 dB | -80.0 dB |
| Acoustic | 0.0 | 0.0 | -22 dB | -80.0 dB |
| Master | 0.0 | 0.0 | -9 dB | -80.0 dB |

### Ivories

- ParamID count: **8**, Meters: **0**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `input` | Input | dB | -18.0 | 18.0 | 0.0 | Linear |
| 1 `piano` | Voicing | - | -50.0 | 50.0 | 0.0 | Linear |
| 2 `delayon` | Slap | - | 0.0 | 1.0 | 0.0 | Toggle |
| 3 `delaylevel` | Slap Level | dB | -24.0 | 0.0 | -13.6 | Linear |
| 4 `doubleron` | Thicken | - | 0.0 | 1.0 | 0.0 | Toggle |
| 5 `doublerlevel` | Thicken Level | dB | -24.0 | 0.0 | -8.7 | Linear |
| 6 `output` | Output | dB | -18.0 | 18.0 | 0.0 | Linear |
| 7 `analog` | Hum | - | 0.0 | 1.0 | 0.0 | Toggle |

**Producer sweet-spot starting numbers**

| Context | Input | Voicing | Slap | Slap Level |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 dB | 0.0 | 0.0 | -13.6 dB |
| 808/Bass | 0.0 dB | 0.0 | 0.0 | -13.6 dB |
| Acoustic | 0.0 dB | 0.0 | 0.0 | -13.6 dB |
| Master | 0.0 dB | 0.0 | 0.0 | -13.6 dB |

### Kingpin

- ParamID count: **9**, Meters: **2**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `sens` | Pickup | - | -50.0 | 50.0 | 0.0 | Linear |
| 1 `compress` | Compress | % | 0.0 | 100.0 | 0.0 | Linear |
| 2 `gate` | Gate | - | -50.0 | 50.0 | -50.0 | Linear |
| 3 `fx` | Ambience | % | 0.0 | 100.0 | 0.0 | Linear |
| 4 `bass` | Bass | - | 0.0 | 5.0 | 0.0 | Linear |
| 5 `treble` | Treble | - | 0.0 | 5.0 | 0.0 | Linear |
| 6 `output` | Output | dB | -10.0 | 10.0 | 0.0 | Linear |
| 7 `meter` | Meter | - | 0.0 | 2.0 | 1.0 | Choice |
| 8 `analog` | Hum | - | 0.0 | 1.0 | 0.0 | Toggle |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| INPUT | VU | -20.0 | 3.0 |
| OUTPUT | VU | -20.0 | 3.0 |

**Producer sweet-spot starting numbers**

| Context | Pickup | Compress | Gate | Ambience |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 | 0.0 % | -50.0 | 0.0 % |
| 808/Bass | 0.0 | 0.0 % | -50.0 | 0.0 % |
| Acoustic | 0.0 | 0.0 % | -50.0 | 0.0 % |
| Master | 0.0 | 0.0 % | -50.0 | 0.0 % |

### Lofi

- ParamID count: **15**, Meters: **0**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `drive` | Drive | % | 0.0 | 100.0 | 0.0 | Linear |
| 1 `type` | Tape Type | - | 0.0 | 2.0 | 1.0 | Choice |
| 2 `wow` | Wow | % | 0.0 | 100.0 | 0.0 | Linear |
| 3 `flutter` | Flutter | % | 0.0 | 100.0 | 0.0 | Linear |
| 4 `hiss` | Hiss | % | 0.0 | 100.0 | 0.0 | Linear |
| 5 `age` | Age | % | 0.0 | 100.0 | 0.0 | Linear |
| 6 `output` | Output | dB | -18.0 | 18.0 | 0.0 | Linear |
| 7 `crackle` | Crackle | % | 0.0 | 100.0 | 0.0 | Linear |
| 8 `noise` | Noise | % | 0.0 | 100.0 | 0.0 | Linear |
| 9 `wear` | Wear | % | 0.0 | 100.0 | 0.0 | Linear |
| 10 `warp` | Warp | % | 0.0 | 100.0 | 0.0 | Linear |
| 11 `monolows` | Mono Lows | - | 0.0 | 1.0 | 0.0 | Toggle |
| 12 `bits` | Bits | - | 1.0 | 24.0 | 8.0 | Linear |
| 13 `downsample` | Downsample | x | 1.0 | 50.0 | 4.0 | Log |
| 14 `mix` | Mix | % | 0.0 | 100.0 | 0.0 | Linear |

**Producer sweet-spot starting numbers**

| Context | Drive | Tape Type | Wow | Flutter |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 % | 1.0 | 0.0 % | 0.0 % |
| 808/Bass | 0.0 % | 1.0 | 0.0 % | 0.0 % |
| Acoustic | 0.0 % | 1.0 | 0.0 % | 0.0 % |
| Master | 0.0 % | 1.0 | 0.0 % | 0.0 % |

### Middleman

- ParamID count: **6**, Meters: **2**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `low` | Low | % | 0.0 | 100.0 | 0.0 | Linear |
| 1 `high` | High | % | 0.0 | 100.0 | 0.0 | Linear |
| 2 `punch` | Snap | % | 0.0 | 100.0 | 0.0 | Linear |
| 3 `master` | All | dB | -24.0 | 6.0 | 0.0 | Linear |
| 4 `center` | Center | dB | -60.0 | 6.0 | 0.0 | Linear |
| 5 `sides` | Sides | dB | -60.0 | 6.0 | 0.0 | Linear |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| OUT L | dBFS | -36.0 | 0.0 |
| OUT R | dBFS | -36.0 | 0.0 |

**Producer sweet-spot starting numbers**

| Context | Low | High | Snap | All |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 0.0 % | 0.0 % | 0.0 % | 0.0 dB |
| 808/Bass | 0.0 % | 0.0 % | 0.0 % | 0.0 dB |
| Acoustic | 0.0 % | 0.0 % | 0.0 % | 0.0 dB |
| Master | 0.0 % | 0.0 % | 0.0 % | 0.0 dB |

### ReelMoney

- ParamID count: **15**, Meters: **2**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `speed` | Speed | - | 0.0 | 1.0 | 1.0 | Choice |
| 1 `monitor` | Monitor | - | 0.0 | 1.0 | 0.0 | Choice |
| 2 `bias` | Bias | - | 0.0 | 1.0 | 1.0 | Choice |
| 3 `intotape` | Into Tape | dB | -18.0 | 18.0 | 0.0 | Linear |
| 4 `offtape` | Off Tape | dB | -18.0 | 18.0 | 0.0 | Linear |
| 5 `link` | Link | - | 0.0 | 1.0 | 1.0 | Toggle |
| 6 `tapelevel` | Tape Level | nWb/m | 150.0 | 1020.0 | 185.0 | Log |
| 7 `wobble` | Wobble | - | 0.0 | 100.0 | 0.0 | Linear |
| 8 `hiss` | Hiss | dB | -41.0 | 0.0 | -41.0 | Linear |
| 9 `echotime` | Echo Time | ms | 1.0 | 500.0 | 133.0 | Log |
| 10 `echostyle` | Echo Style | - | 0.0 | 1.0 | 1.0 | Choice |
| 11 `echolevel` | Echo Level | - | 0.0 | 100.0 | 0.0 | Linear |
| 12 `echotone` | Echo Tone | Hz | 200.0 | 16000.0 | 3500.0 | Log |
| 13 `meter` | Meter | - | 0.0 | 1.0 | 1.0 | Choice |
| 14 `vuzero` | VU Zero | dBFS | -24.0 | -8.0 | -18.0 | Linear |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| INPUT | VU | -20.0 | 3.0 |
| OUTPUT | VU | -20.0 | 3.0 |

**Producer sweet-spot starting numbers**

| Context | Speed | Monitor | Bias | Into Tape |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 1.0 | 0.0 | 1.0 | 0.0 dB |
| 808/Bass | 1.0 | 0.0 | 1.0 | 0.0 dB |
| Acoustic | 1.0 | 0.0 | 1.0 | 0.0 dB |
| Master | 1.0 | 0.0 | 1.0 | 0.0 dB |

### Setup

- ParamID count: **30**, Meters: **2**

**Dials / Sliders / Switches**

| ParamID | Display | Unit | Min | Max | Default | Taper |
|--------:|:--------|:-----|----:|----:|--------:|:------|
| 0 `freq` | Freq | Hz | 30.0 | 18000.0 | 18000.0 | Log |
| 1 `combdelay` | Comb Delay | ms | 11.0 | 28.0 | 15.0 | Linear |
| 2 `gain` | Gain | dB | -80.0 | 0.0 | 0.0 | Linear |
| 3 `res` | Res | % | 0.0 | 100.0 | 0.0 | Linear |
| 4 `combfeedback` | Comb Feedback | % | 0.0 | 100.0 | 0.0 | Linear |
| 5 `slope` | Slope | - | 0.0 | 1.0 | 0.0 | Choice |
| 6 `spread` | Spread | % | -50.0 | 50.0 | 0.0 | Linear |
| 7 `smooth` | Glide | % | 0.0 | 100.0 | 0.0 | Linear |
| 8 `drive` | Drive | % | 0.0 | 100.0 | 0.0 | Linear |
| 9 `crush` | Crush | % | 0.0 | 100.0 | 0.0 | Linear |
| 10 `lforate` | LFO Rate | Hz | 0.1 | 100.0 | 1.0 | Log |
| 11 `lfonote` | LFO Note | - | 0.0 | 7.0 | 6.0 | Choice |
| 12 `lfosync` | LFO Sync | - | 0.0 | 1.0 | 1.0 | Toggle |
| 13 `lfowave` | LFO Wave | - | 0.0 | 4.0 | 0.0 | Choice |
| 14 `seqrate` | Seq Rate | Hz | 0.1 | 50.0 | 8.0 | Log |
| 15 `seqnote` | Seq Note | - | 0.0 | 5.0 | 5.0 | Choice |
| 16 `seqsync` | Seq Sync | - | 0.0 | 1.0 | 1.0 | Toggle |
| 17 `swing` | Swing | % | 0.0 | 75.0 | 0.0 | Linear |
| 18 `last` | Last Step | - | 1.0 | 16.0 | 16.0 | Linear |
| 19 `delaytime` | Delay Time | ms | 50.0 | 1000.0 | 250.0 | Log |
| 20 `delaynote` | Delay Note | - | 0.0 | 5.0 | 2.0 | Choice |
| 21 `delaysync` | Delay Sync | - | 0.0 | 1.0 | 1.0 | Toggle |
| 22 `delayright` | Delay Right | - | 0.0 | 2.0 | 0.0 | Choice |
| 23 `delayfeedback` | Delay Feedback | % | 0.0 | 100.0 | 0.0 | Linear |
| 24 `delaymix` | Delay Dry/Wet | % | 0.0 | 100.0 | 0.0 | Linear |
| 25 `delayanalog` | Delay Style | - | 0.0 | 1.0 | 0.0 | Choice |
| 26 `delayroute` | Delay Route | - | 0.0 | 1.0 | 0.0 | Choice |
| 27 `mix` | Mix | % | 0.0 | 100.0 | 0.0 | Linear |
| 28 `input` | Input | dB | -40.0 | 10.0 | 0.0 | Linear |
| 29 `output` | Output | dB | -40.0 | 10.0 | 0.0 | Linear |

**Meters / LEDs**

| Meter | Unit | Min | Max |
|:------|:-----|----:|----:|
| STEP | - | 1.0 | 16.0 |
| FOLLOW | - | 0.0 | 1.0 |

**Producer sweet-spot starting numbers**

| Context | Freq | Comb Delay | Gain | Res |
|:--------|:-----|:-----|:-----|:-----|
| Vocals | 120 Hz / 3 kHz / 10 kHz | 15.0 ms | 0.0 dB | 0.0 % |
| 808/Bass | 40 Hz / 80 Hz / 2 kHz | 15.0 ms | 0.0 dB | 0.0 % |
| Acoustic | 80 Hz / 1.2 kHz / 8 kHz | 15.0 ms | 0.0 dB | 0.0 % |
| Master | 60 Hz / 300 Hz / 8 kHz | 15.0 ms | 0.0 dB | 0.0 % |

## Gatekeeper Quick Reference

Run anytime to re-verify every ParamID, meter, UI asset and DAW path:

```
python tools/hem_gatekeeper.py
python tools/daw_audit.py            # scan, then (optionally) --install --strictness 10
```
