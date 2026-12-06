#include "motor.h"
#include "math.h"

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

    setMotorLeftDirection(0);
    setMotorRightDirection(0);
}

static void initPwm(){

    T4CONbits.TMR4ON = 0;

    T4CONbits.T4CKPS = 0b1;    
    T4CONbits.T4OUTPS = 0b0; 

    PR4 = 255;
    TMR4 = 0;             
    T4CONbits.TMR4ON = 1;


    CCP1CONbits.CCP1M = 0b1100;
    CCPTMRS0bits.C1TSEL = 0b01;
    CCPR1L = 100;

    CCP2CONbits.CCP2M = 0b1100;
    CCPTMRS0bits.C2TSEL = 0b01;
    CCPR2L = 100;

    TRISCbits.TRISC2 = 0;
    TRISCbits.TRISC1 = 0;
}


static void initSmoothSet(void){
    T6CONbits.TMR6ON = 0;

    T6CONbits.T6CKPS = 0b01;
    T6CONbits.T6OUTPS = 0b1111;
    PR6 = 249;

    PIR5bits.TMR6IF = 0;
    PIE5bits.TMR6IE = 1; 

    INTCONbits.PEIE = 1;
    INTCONbits.GIE = 1;

    T6CONbits.TMR6ON = 1;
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
    LATDbits.LATD0 = direction==0;
    LATDbits.LATD1 = direction!=0;
    
}
static void setMotorRightDirection(uint8_t direction){
    LATDbits.LATD2 = direction==0;
    LATDbits.LATD3 = direction!=0;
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
        motors->motorPwmLeft = (uint8_t)(fabsf(left) * PR4);
    }
    else
    {
        motors->motorPwmLeft = 0;
    }

    // Правый двигатель
    if (rightDir == motors->rightDir)
    {
        motors->motorPwmRight = (uint8_t)(fabsf(right) * PR4);
    }
    else
    {
        motors->motorPwmRight = 0;
    }
}