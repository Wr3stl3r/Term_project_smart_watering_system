const int SensorPin = A0; // this is the sensor pin.
const int PumpPin = 7; // this is the pump pin.

const int PumpON = HIGH;  // Set these high and low depending on what your relay is. In our group some of us have relay
const int PumpOFF = LOW;   // active high and others have relay active low so swap these for what your relay is.

const int Dry = 550;   // 550 is what the sensor will deem as dry soil
const int Wet = 203;   // 203 is what the sensor will deem as wet soil.

const int START = 30;  // start watering when we reach this percentage or below
const int STOP = 45;  // Stop wattering when we reach this percentage or above.

const unsigned long ReadInterval = 1000; // this tells us how often to check on our timers and so forth.
const unsigned long PumpRuntime = 10000UL; // this tells us how long to run the pump when we turn on.
const unsigned long WaitTime = 600000UL; // this tells us to wait after we pump water beacuse
                                        // if we dont wait the sensor can get pooled with water
                                        // after a small session and will read incorrectly to the
                                        //soil moisture level

bool PumpBoolean = false; // This tells us to not start with the pump on because when you turn on
                     // the arduino it will start pumping immediatly as a bug for a second while
                     // it loads everything

unsigned long PumpStartedAt = 0; // these two are for our counters for how long we run the pump
unsigned long PumpStoppedAt = 0; // and when we stop pumping and for how long that has been.
unsigned long LastRead = 0; // same thing as above but for the read interval.
bool EverWatered = false; // without this part you have to wait the 10 minutes after starting before
                          // you can water so you put this so you know you havent watered yet and if
                          // the soil is dry then you can start right off the bat after turning on
                          // the circuit.

int MoisturePercentage() { 
                     // this whole first section is just to debug start up. when you first plug in things
                     // sometimes there are spikes in voltage and such so this is kinda like a debouncer
                     // but instead of for a button its for the system when you first plug it in and start.
  long sum = 0;
  for (int i = 0; i < 10; i++) {
    sum += analogRead(SensorPin); // this helps us get the sensor pin values so we can make a percentage out of it.
    delay(5); // when you dont delay it read it so fast and sometimes glitches out so this stays here.
  }
                                                    // this whole secon session is just mapping out
                                                    // the 550 - 203 values that come from the sensor
                                                    // into like a percentage that we can check against
                                                    // in a more humanly readable way.
  int raw = sum / 10;
  int pct = map(raw, Dry, Wet, 0, 100);
  return constrain(pct, 0, 100);
}


void setPump(bool on) { // This is how we start our watering process
  PumpBoolean = on; // if we pass a true then we pass the If statement and start pumping otherwise we go to fase and we stop pumping. 
  if (PumpBoolean) { // true case
    digitalWrite(PumpPin, PumpON); // turn relay on.
    PumpStartedAt = millis(); // this one is nice because its not an interupt because the arduino keeps track of these seconds and we can use that
  }
  else { // fase case
    digitalWrite(PumpPin, PumpOFF); // turn relay off.
    PumpStoppedAt = millis(); // same as above comment on line 56.
    EverWatered = true; // this checks if we have ever watered before because we dont want to wait 10 minutes after startup if we are ready to water
                        // and our soil is dry.
  };
}

void setup() {
  pinMode(PumpPin, OUTPUT); // Sets the PumpPin as an output pin.
  pinMode(SensorPin, INPUT); // Sets the SensorPin as an input pin.
  digitalWrite(PumpPin, PumpOFF); // make sure pump starts OFF
  Serial.begin(9600); // start our baud rate so we can debug in the console.
  Serial.println(F("Smart Watering System starting")); // print the starting text for debugging.
}

void loop() {
  unsigned long now = millis(); // these next three lines of code just tell us to wait out the read interval and we basically 
                                // just check if weve hit that 1 second for the read interval and if so then we continue
                                // Otherwise we will just wait till we do and then we continue on.
  if (now - LastRead < ReadInterval) return;
  LastRead = now;

  int Percentage = MoisturePercentage(); // This whole section is basically just printing out to our screen whats going on withe the percentages
                                         // so we can see if the system is behaving properly.
  Serial.print(F("Moisture: "));
  Serial.print(Percentage);
  Serial.print(F("%  Pump: "));
  Serial.println(PumpBoolean ? F("ON") : F("OFF")); // printing whether the pump is on and running or off and not running.
  Serial.println(analogRead(SensorPin)); // this will return the values the sensor is reading, use these to calibrate DRY_VALUE and WET_VALUE

  if (PumpBoolean) { // This one basically is looking to see if our pump is on, and if its on then we are going to run until we hit the
                     // Moisture percentage or the PumpRuntime value to turn it off. its not needed but it is a backup incase the senor
                     // is reading the wrong values and we are drowing our plant. This will shut it off after 10 seconds if that happens.
    if (Percentage >= STOP || (now - PumpStartedAt) >= PumpRuntime) { // This is an OR statement so if the percentage is reached OR the
                                                                      // timer goes off then we stop.
      setPump(false); // turns pump off.
    }
  } 
  else { // this one is the opposite of the above one where we are looking if the moisture in the soil is too low and the timer is finished
         // then we can turn the water pump on and begin watering the plant.
    bool Cooldown = !EverWatered || (now - PumpStoppedAt) >= WaitTime;
    if (Percentage <= START && Cooldown) { // This is an OR statement so if the percentage is lower than the percentage we want to water at,
                                           // and the waiting time is done then we can pass her and start the watering.
      setPump(true); // turns pump on.
    }
  }
}
