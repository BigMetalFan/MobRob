#include "motor.h"
#include "math.h"
#include "measure.h"

volatile control_t control;
volatile motors_t motors;

static void setMotorLeftDirection(uint8_t direction);
static void setMotorRightDirection(uint8_t direction);

static void initDirection(){
    //Направление 1 мотора
    TRISDbits.TRISD0 = 0;
    TRISDbits.TRISD1 = 0;

    //Направление 2 мотора
    TRISDbits.TRISD2 = 0;
    TRISDbits.TRISD3 = 0;

    LATDbits.LATD4 = 1;
    TRISDbits.TRISD4 = 0;

    setMotorLeftDirection(0);
    setMotorRightDirection(0);
}

static void initPwm(){
    T2CONbits.TMR2ON = 0;

    T2CONbits.T2CKPS = 0b10;    // Prescaler 1:16
    T2CONbits.T2OUTPS = 0b0;    // Postscaler 1:1

    PR2 = 249;             // Период 1 мс до postscaler
    TMR2 = 0;              

    PIR1bits.TMR2IF = 0;   
    PIE1bits.TMR2IE = 1;   


    CCP1CONbits.CCP1M = 0b1100;
    CCPR1L = 100;

    CCP2CONbits.CCP2M = 0b1100;
    CCPR2L = 100;

    TRISCbits.TRISC2 = 0;
    TRISCbits.TRISC1 = 0;
    T2CONbits.TMR2ON = 1;
}

#define SMOOTH_VEL 20   //Увеличивает уставку двигателей на SMOOTH_VEL каждые 50 мс
#define TIM0_PERIOD (65536UL - 25000UL)

static void initSmoothSet(void)
{
    T0CONbits.TMR0ON = 0;

    T0CONbits.T08BIT = 0;    // 16-битный режим
    T0CONbits.T0CS = 0;      // Fosc/4
    T0CONbits.PSA = 0;       // Использовать предделитель
    T0CONbits.T0PS = 0b001;  // 1:4

    TMR0H = TIM0_PERIOD >> 8;
    TMR0L = TIM0_PERIOD & 0xFF; //Период 50 мс

    INTCONbits.TMR0IF = 0;
    INTCONbits.TMR0IE = 1;
    INTCONbits.PEIE = 1;
    INTCONbits.GIE = 1;

    T0CONbits.TMR0ON = 1;
}

void smoothTimerInterruptHandler(){
    TMR0H = TIM0_PERIOD >> 8;
    TMR0L = TIM0_PERIOD & 0xFF;

    calculatePwmSet(&control, &motors);
    applyMotorsDirection(&control, &motors);

    smoothSet(motors.motorPwmLeft, &motors.motorSmoothPwmLeft);
    smoothSet(motors.motorPwmRight, &motors.motorSmoothPwmRight);

    CCPR1L = motors.motorSmoothPwmLeft;
    CCPR2L = motors.motorSmoothPwmRight;
}

void initMotors(){
    initDirection();
    initPwm();
    initSmoothSet();
}


static int sign(int x) {
    return (x > 0) - (x < 0);
}

void smoothSet(uint8_t set, volatile uint8_t *smoothSet){
    if(set!=*smoothSet){
        int dif = (int)set - (int)*smoothSet;
        if(abs(dif) < SMOOTH_VEL){
             *smoothSet = set;
             return;
        }

        *smoothSet = (uint8_t)(*smoothSet + sign(dif)*SMOOTH_VEL);
    }
}

static void setMotorLeftDirection(uint8_t direction){
    //LATDbits.LATD0 = direction;
    //LATDbits.LATD1 = direction;
    LATDbits.LATD0 = direction == 1;
    LATDbits.LATD2 = direction != 1;
}
static void setMotorRightDirection(uint8_t direction){
    //LATDbits.LATD2 = direction;
    //LATDbits.LATD3 = direction;
    LATDbits.LATD1 = direction == 1;
    LATDbits.LATD3 = direction != 1;
}

void applyMotorsDirection(control_t *control, motors_t *motors){
    uint8_t leftDir = (control->power - control->steering) < 0.0f;

    uint8_t rightDir = (control->power + control->steering) < 0.0f;

    if (CCPR1L == 0 && motors->leftDir != leftDir)
    {
        setMotorLeftDirection(leftDir);
        motors->leftDir = leftDir;
    }

    if (CCPR2L == 0 && motors->rightDir != rightDir)
    {
        setMotorRightDirection(rightDir);
        motors->rightDir = rightDir;
    }
}

void calculatePwmSet(control_t *control,motors_t *motors){
    float left  = control->power - control->steering;
    float right = control->power + control->steering;

    //Нормализация
    float max = fmaxf(fabsf(left), fabsf(right));

    if (max > 1.0f)
    {
        left  /= max;
        right /= max;
    }

    // Требуемые направления
    uint8_t leftDir  = (left < 0.0f);
    uint8_t rightDir = (right < 0.0f);

    // Левый двигатель
    if (leftDir == motors->leftDir)
    {
        motors->motorPwmLeft = (uint8_t)(fabsf(left) * PR2);
    }
    else
    {
        motors->motorPwmLeft = 0;
    }

    // Правый двигатель
    if (rightDir == motors->rightDir)
    {
        motors->motorPwmRight = (uint8_t)(fabsf(right) * PR2);
    }
    else
    {
        motors->motorPwmRight = 0;
    }
}