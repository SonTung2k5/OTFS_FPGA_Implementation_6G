# Oscilloscope measurement: handoff for the report

Content of slides 36–42 of `VHDL.pptx` as they stand on 23/12/2026. Text and tables are copied from the slides without changes. Section numbers such as "6.2" refer to the slides, not to the report.

Images are in `figures/oscilloscope/`, cropped from the slides with the labels drawn on them. The file name starts with the slide number. In LaTeX:

```latex
\includegraphics[width=\linewidth]{figures/oscilloscope/s36_bench.jpg}
```

## Slide 36: 7.6 Oscilloscope test bench

![Measurement bench: oscilloscope, DE2-115 board, R-2R DAC on a breadboard, probe and cables](figures/oscilloscope/s36_bench.jpg)

`s36_bench.jpg`: Measurement bench: oscilloscope, DE2-115 board, R-2R DAC on a breadboard, probe and cables.

|   | Part | Role and connection |
|---|---|---|
| 1 | Oscilloscope | Keysight EDUX1002G, channel 1, 500 mV/div |
| 2 | DE2-115 | Runs the whole OTFS transmitter and receiver |
| 3 | JP5 header | Pins 13–20: 8 DAC bits. Pin 12: ground |
| 4 | R-2R DAC | 8 bits, 1 kΩ and 2 kΩ, turns samples into volts |
| 5 | Probe tip | On V_out, the node of the highest bit |
| 6 | Ground clip | On the DAC ground, tied to JP5 pin 12 |
| 7 | RS-232 | Carries the I/Q samples to and from the PC |
| 8 | USB-Blaster | Loads the FPGA image |

The PC is outside the photo. It takes the samples, adds the radio channel in software and sends them back to the board.

## Slide 37: 7.7 What we measure

![Signal path of the measurement, drawn with shapes on the slide](figures/oscilloscope/s37_signal_path.png)

`s37_signal_path.png`: Signal path of the measurement, drawn with shapes on the slide.

| Step | Measurement | Mobile situation it stands for | Question it answers |
|---|---|---|---|
| 1 | Waveform A and B, two static paths | Phone at rest, one echo from a building | What does one echo do to the signal? |
| 2 | Waveform A and B, three paths, Doppler, noise | High-speed rail at 3.5 GHz, about 310 km/h | Does the receiver still recover the bits? |
| 3 | Spectrum of A and B | Same high-speed rail channel | Which frequencies does the channel weaken? |

The FPGA stores the samples of the last frame and replays the I part to the DAC at 2 million samples per second, so one step on the screen is one sample, 0.5 µs. After steps 1 and 2 we also read the bit errors counted by the FPGA.

## Slide 38: 7.8 Step 1: two static paths

![Oscilloscope photo before the channel, 500 mV and 2 microseconds per division](figures/oscilloscope/s38_two_paths_before.jpg)

`s38_two_paths_before.jpg`: Oscilloscope photo before the channel, 500 mV and 2 microseconds per division.

![Oscilloscope photo after the channel, 500 mV and 2 microseconds per division](figures/oscilloscope/s38_two_paths_after.jpg)

`s38_two_paths_after.jpg`: Oscilloscope photo after the channel, 500 mV and 2 microseconds per division.

![Chart of the sample levels before and after the channel](figures/oscilloscope/s38_two_paths_overlay.png)

`s38_two_paths_overlay.png`: Chart of the sample levels before and after the channel.

A. Before the channel (SW0 down)

B. After the channel (SW0 up)

| App setting | Value |
|---|---|
| Channel | Two static paths, no motion |
| Path 1 | 0 µs, gain 0.85 |
| Path 2 | 0.5 µs, gain 0.30 − 0.10j |
| Noise | none added |
| Receiver | estimates the channel itself |
| Offset, frames | 0 samples, 10 frames |

0 / 2,560

bit errors, BER = 0  
counted by the FPGA

A and B on top of each other, level of each step read from the two photos

The step right after the peak rises from 1.91 V to 2.28 V: the echo of the peak arrives one sample (0.5 µs) later and adds to it.  
Where the previous step is low, the echo pulls the level down.  
In a mobile network this is a phone at rest that also hears a wall: 0.5 µs is 150 m of extra path.

## Slide 39: 7.9 Step 2: high-speed rail channel, three paths with Doppler

![Oscilloscope photo before the channel, 500 mV and 2 microseconds per division](figures/oscilloscope/s39_high_speed_rail_before.jpg)

`s39_high_speed_rail_before.jpg`: Oscilloscope photo before the channel, 500 mV and 2 microseconds per division.

![Oscilloscope photo after the channel, 500 mV and 2 microseconds per division](figures/oscilloscope/s39_high_speed_rail_after.jpg)

`s39_high_speed_rail_after.jpg`: Oscilloscope photo after the channel, 500 mV and 2 microseconds per division.

![Chart of the sample levels before and after the channel](figures/oscilloscope/s39_high_speed_rail_overlay.png)

`s39_high_speed_rail_overlay.png`: Chart of the sample levels before and after the channel.

A. Before the channel (SW0 down)

B. After the channel (SW0 up)

| App setting | Value |
|---|---|
| Channel | Three paths, high-speed rail |
| Path 1 | 0 µs, 0 Hz, gain 0.85 |
| Path 2 | 0.5 µs, +500 Hz, 0.30 − 0.10j |
| Path 3 | 1.0 µs, −1000 Hz, 0.18 + 0.12j |
| Noise | SNR 25 dB |
| Receiver | estimates the channel itself |
| Offset, frames | 0 samples, 10 frames |

0 / 2,560

bit errors, BER = 0  
counted by the FPGA

A and B on top of each other, level of each step read from the two photos

In a mobile network this is a train at about 310 km/h, 3.5 GHz: 1000 Hz of Doppler, echoes 150 m and 300 m longer.  
The step after the peak moves from 1.91 V to 2.54 V.  
The FPGA found all three paths in every frame, with no bit error observed.

## Slide 40: 7.10 Step 3: the spectrum before and after the channel

![Oscilloscope FFT before the channel, 0 to 1 MHz, 5 dB per division](figures/oscilloscope/s40_spectrum_before.jpg)

`s40_spectrum_before.jpg`: Oscilloscope FFT before the channel, 0 to 1 MHz, 5 dB per division.

![Oscilloscope FFT after the channel, 0 to 1 MHz, 5 dB per division](figures/oscilloscope/s40_spectrum_after.jpg)

`s40_spectrum_after.jpg`: Oscilloscope FFT after the channel, 0 to 1 MHz, 5 dB per division.

A. Before the channel (SW0 down)

B. After the channel (SW0 up)

White line = spectrum: 0 to 1 MHz, 100 kHz/div, 5 dB/div. Yellow line = the waveform of the same shot.

| Peak near | A, before | B, after | Change |
|---|---|---|---|
| 134 kHz | −19.6 dBV | −16.2 dBV | +3.4 dB |
| 640 kHz | −20.5 dBV | −25.4 dBV | −4.9 dB |
| 780 kHz | −22.4 dBV | −26.8 dBV | −4.4 dB |

0 / 2,560

The channel does not treat all frequencies alike. The peak near 134 kHz gains about 3 dB, the peaks above 500 kHz lose 4 to 5 dB: the delayed copies add up at one end and cancel at the other. This is frequency-selective fading.

bit errors, same run as step 2  
Three paths, SNR 25 dB  
offset 0, 10 frames

## Slide 41: 7.11 Measured values against the design

| Metric | Target | Measured | Error | Source |
|---|---|---|---|---|
| DAC test ramp: period | 128.0 µs | 127.8 µs | −0.2 % | photo |
| Sample period: width of one step | 0.500 µs | 0.500 µs | < 0.5 % | photo |
| Replay loop: 144 samples + gap | 80.0 µs | 80.4 µs | +0.5 % | photo |
| Output swing: peak to peak, waveform A | 2.04 Vpp | 2.23 Vpp | +9 % | scope |
| Waveform match: correlation with the model, B | 1 | 0.999 | −0.1 % | photo |
| Spectrum change near 134 kHz | +2.5 dB | +3.4 dB | +0.9 dB | photo |
| Spectrum change near 640 kHz | −4.5 dB | −4.9 dB | −0.4 dB | photo |
| Spectrum change near 780 kHz | −4.0 dB | −4.4 dB | −0.4 dB | photo |
| Doppler of path 2, estimated by the FPGA | 500 Hz | 482 Hz | −3.6 % | board |
| Doppler of path 3, estimated by the FPGA | −1000 Hz | −992 Hz | −0.8 % | board |
| Bit error rate, three paths, SNR 25 dB | 0 | 0 / 2,560 | 0 | board |

Target: design value or Python model of the same frame.  
Scope: value shown by the oscilloscope. Photo: read from its screen photos. Board: counted or estimated by the FPGA, Doppler is the mean of 10 frames.  
BER = bit errors / bits checked

The output swing is 9 % high, read by the Pk-Pk function of the oscilloscope. The cause is still open; it scales A and B alike, so the comparison holds.  
THD and SFDR are not listed: they need a single tone, and OTFS fills the whole band.

## Slide 42: 7.12 What the oscilloscope measurement shows

0.999

−4 to −5 dB

0 / 2,560

correlation with the design model

above 500 kHz

bit errors

The signal is right

The channel damage is visible

The receiver undoes it

The waveform on the screen follows the Python model step by step.  
Timing is within 0.5 %: 0.5 µs per sample, 80 µs per loop.

Echoes move single steps by up to 0.6 V.  
The spectrum loses power at high frequencies and gains it at low ones.

The FPGA finds the paths on its own: two of two, then three of three.  
No bit error was observed, at rest or at high-speed rail Doppler.

What this measurement does not show

- The screen shows a replay from FPGA memory, and only the I part; the samples themselves travel over RS-232.
- The channel is a model on the PC with the numbers of a high-speed rail link. No radio link was used.
- Bit errors are counted by the FPGA. The oscilloscope cannot measure BER.
- The bench does not compare OTFS with OFDM. That comparison is in 6.2, by simulation, and shows the gain at high Doppler.
- Ten frames per channel were checked, and the only noise level measured here is SNR 25 dB.
