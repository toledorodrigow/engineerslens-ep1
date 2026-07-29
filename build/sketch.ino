// Rod's Science — Biosensor ep.1: the signal chain you can actually build.
//
// This is the ELECTRONIC half of the machine from the video, running for real:
//
//   physical (temperature) --> transducer (NTC) --> voltage --> ADC (A0) --> computer (Serial number)
//
// The bio "recognition" half (antibody/enzyme/DNA) can't be simulated here — but every
// biosensor ends in exactly this chain. Drag the sensor's temperature slider while it runs
// and watch the number change. Open Serial Monitor (or Serial Plotter) to see the readout.

const float BETA = 3950;          // NTC beta coefficient — matches the Wokwi sensor's default

void setup() {
  Serial.begin(9600);
  Serial.println("temp_C");       // header line — nice for the Serial Plotter
}

void loop() {
  // ADC: the messy analog voltage becomes a clean integer, 0..1023 (that's the "1s and 0s" beat)
  int adc = analogRead(A0);

  // convert the divider voltage back to temperature (Steinhart–Hall / beta form)
  float celsius = 1.0 / (log(1.0 / (1023.0 / adc - 1.0)) / BETA + 1.0 / 298.15) - 273.15;

  Serial.println(celsius, 1);     // "the computer finally gets a number"
  delay(500);
}
