volatile long encoderCount = 0;
int encoderPinA = 2;
int encoderPinB = 3;
int pwmPin = 7;
int INA = 12;
int INB = 13;

long int Time[30];
long int Count[30];

int dutyPercent = 10;

void ISREncoderA(){
    if(digitalRead(encoderPinA) == digitalRead(encoderPinB)){
        encoderCount++;
    }
    else encoderCount--;

}

void ISREncoderB(){
    if(digitalRead(encoderPinA) != digitalRead(encoderPinB)){
        encoderCount++;
    }
    else encoderCount--;
    
}

void setup(){
    Serial.begin(115200);
    while(!Serial);
    pinMode(encoderPinA, INPUT_PULLUP);
    pinMode(encoderPinB, INPUT_PULLUP);

    attachInterrupt(digitalPinToInterrupt(encoderPinA), ISREncoderA, CHANGE);
    attachInterrupt(digitalPinToInterrupt(encoderPinB), ISREncoderB, CHANGE);

    pinMode(INA, OUTPUT);
    pinMode(INB, OUTPUT);
    pinMode(pwmPin, OUTPUT);

    float duty = dutyPercent*255/100;
    digitalWrite(INA, HIGH);
    digitalWrite(INB, LOW);
    analogWrite(pwmPin,duty);

    
}

void loop(){

    for(int i = 0;i<30;i++){
        Time[i] = micros();
        Count[i] = encoderCount;
        delay(100);
    }

    Serial.println("START");
    analogWrite(pwmPin, 0);
    for (int i = 0; i < 30; i++) {
    Serial.print(Time[i]);
    Serial.print(",");
    Serial.println(Count[i]);
    }
    
    while(1);
}


