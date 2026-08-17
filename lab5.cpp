#define LOG_SAMPLES 1000 // 1000 samples @ 10ms = 10 seconds of data

volatile int logIndex = 0; 
volatile bool logDone = false; 
volatile float velocity_deg_s = 0.0; 

long count = 0;       // Current encoder count
long prevcount = 0;   // Previous encoder count
float dt = 0.01;      // Time step of 10 milliseconds (0.01 seconds)
float velocityBuffer[LOG_SAMPLES]; // Buffer to store 1000 speed values

// --- Encoder Interrupts ---
void ISREncoderA(){
  if (digitalRead(2) == digitalRead(3)){
    count++;
  } else {
    count--;
  }
}

void ISREncoderB(){
  if (digitalRead(2) != digitalRead(3)){
    count++;
  } else {
    count--;
  }
}

void setup() { 
  Serial.begin(115200); 
  while (!Serial); // Wait for the Octave script to connect
  
  // Setup pins for Encoder
  pinMode(2, INPUT_PULLUP);
  pinMode(3, INPUT_PULLUP);
  
  // Setup pins for Motor Control
  pinMode(7, OUTPUT);  // PWM pin
  pinMode(12, OUTPUT); // Direction pin 1
  pinMode(13, OUTPUT); // Direction pin 2

  // Attach hardware interrupts to read the encoder pins
  attachInterrupt(digitalPinToInterrupt(2), ISREncoderA, CHANGE);
  attachInterrupt(digitalPinToInterrupt(3), ISREncoderB, CHANGE);

  // Initialize the timer last
  tc0_setup(); 
} 

void tc0_setup() { 
  PMC->PMC_PCER0 |= (1 << ID_TC0); // Turn on clock for Timer 0
  
  TC0->TC_CHANNEL[0].TC_CMR = 
    TC_CMR_TCCLKS_TIMER_CLOCK3 |  // Use MCK/32 clock (2,625,000 Hz)
    TC_CMR_WAVE |                 // Waveform mode 
    TC_CMR_WAVSEL_UP_RC;          // Count up to RC value, then reset  
  
  // Set RC for a 10 ms period (100Hz)
  // Formula: RC = TimerClock * Period = 2,625,000 * 0.01 = 26,250
  TC0->TC_CHANNEL[0].TC_RC = 26250; 
  
  TC0->TC_CHANNEL[0].TC_IER = TC_IER_CPCS; // Enable compare-match interrupt
  NVIC_EnableIRQ(TC0_IRQn);                // Enable interrupt in NVIC main controller
  
  TC0->TC_CHANNEL[0].TC_CCR = 
    TC_CCR_CLKEN |     // Enable clock 
    TC_CCR_SWTRG;      // Start timer from zero 
} 

void TC0_Handler() { 
  TC0->TC_CHANNEL[0].TC_SR; // Read status register to clear the interrupt flag

  if (!logDone) { 
    // 1. Calculate how many ticks happened in the last 10ms
    long ticks_this_step = count - prevcount;
    
    // 2. Compute Velocity in degrees/second
    // Multiply by 360 to get degrees.
    // Divide by 7420 (which is 2000 ticks/rev * 3.71 gear ratio from your old code).
    // Divide by dt (0.01s) to get per-second speed.
    velocity_deg_s = (ticks_this_step * 360.0) / (7420.0 * dt);
    
    // 3. Update prevcount for the next time the alarm goes off
    prevcount = count;
    
    // 4. Store the calculated speed in our array
    velocityBuffer[logIndex] = velocity_deg_s; 
    
    logIndex++; // Move to the next slot in the array
    
    if (logIndex >= LOG_SAMPLES) { 
      logDone = true;   // We hit 1000 samples, signal completion 
    } 
  } 
} 

void loop() { 
  if (!logDone) {
    // Motor is running while we collect data
    // Replace '50' with the 10X duty cycle requirement for your roll number
    int dutyCyclePercent = 50; 
    int pwm = (dutyCyclePercent * 255) / 100; // Convert 0-100% to 0-255 for Arduino
    
    analogWrite(7, pwm);
    digitalWrite(12, HIGH);
    digitalWrite(13, LOW);
  } 
  
  // Once 1000 samples are collected, this block runs
  if (logDone) { 
    analogWrite(7, 0); // Stop the motor
    
    // Freeze timer acquisition immediately 
    TC0->TC_CHANNEL[0].TC_CCR = TC_CCR_CLKDIS; // Disables timer 
    NVIC_DisableIRQ(TC0_IRQn);                 // Disables timer interrupt
    
    // Send data to Octave
    Serial.println("START"); 
    for (int i = 0; i < LOG_SAMPLES; i++) { 
      // Print ONLY the velocity, exactly as Octave expects
      Serial.println(velocityBuffer[i], 4); 
    } 
    
    while (1);  // Trap the code in an infinite loop so it stops running
  } 
}