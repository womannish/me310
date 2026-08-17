volatile long count  = 0;
const int enA = 2;
const int enB = 3;
const int pwmPin = 7;
const int INA = 12;
const int INB = 13;
volatile long prevCount = 0;

const float Kp = 20;
float Kd = 2;
float Ki = 0.01;
float integralTerm = 0;
long xdes = 2048*3.71*0.25;


void ISREncoderA(){
    if(digitalRead(enA) == digitalRead(enB)){
        count++;
    }
    else count--;

}

void ISREncoderB(){
    if(digitalRead(enA) != digitalRead(enB)){
        count++;
    }
    else count--;
    
}

void setup(){
    Serial.begin(9600);
    pinMode(enA,INPUT_PULLUP);
    pinMode(enB,INPUT_PULLUP);

    attachInterrupt(digitalPinToInterrupt(enA),ISREncoderA, CHANGE);
    attachInterrupt(digitalPinToInterrupt(enB),ISREncoderB, CHANGE);

    pinMode(pwmPin, OUTPUT);
    pinMode(INA, OUTPUT);
    pinMode(INB, OUTPUT);


}


void loop(){

    float error = xdes - count;
    float testDuty = Kp*(xdes - count) - Kd*(count - prevCount) + Ki*integralTerm;


    if(testDuty>255 && error>0){
        integralTerm = integralTerm;
    }

    else if(testDuty<-255 && error<0){
        integralTerm = integralTerm;
    }
    else{
        integralTerm += error;
    }
    
    float duty = Kp*(xdes - count) - Kd*(count - prevCount) + Ki*integralTerm;

    if(duty>255){
        duty = 255;
    }
    if(duty<-255){
        duty = -255;
    }
    
    if(duty>=0){
        digitalWrite(INA,HIGH);
        digitalWrite(INB,LOW);
        analogWrite(pwmPin,duty);
    }

    if(duty<0){
        digitalWrite(INA,LOW);
        digitalWrite(INB,HIGH);
        duty = -duty;
        analogWrite(pwmPin,duty);
    }

    prevCount = count;
    Serial.println(error);
    delay(100);
}

