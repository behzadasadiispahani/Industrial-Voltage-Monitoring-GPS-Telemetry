/********************************************************************
 *
 *				PIC30F4011.c
 *
 ********************************************************************/

#include "PIC30F4011.h"
int gpsMsgStart = -1;
static int gpsMsgFlag = 0;
int gpsMsgEnd = 0;
int gpsMsgLen = 0;

#define  gpsBufLen 128
unsigned char gpsBuf[gpsBufLen];
unsigned int gpsBufIndex = 0;

////////////////////////////////////////////////////////////////////////////////
volatile UInt64 DateTimeNow = 0;
volatile UInt16 mSecCounter = 0;
volatile UInt16 fiveSecCounter = 0;
volatile UChar8 ADCReady = 0;
volatile UChar8 ADCSampleNumber = 0;
////////////////////////////////////////////////////////////////////////////////
volatile UChar8* bufPtr;
volatile UInt16* buflenPtr;
volatile UInt16* bufoffsetPtr;
////////////////////////////////////////////////////////////////////////////////
volatile UInt16 NextRxPacketPointer = ERXST;
volatile UInt16 NextTxPacketPointer = ETXST;

//////////////////////////////////////Ethernet//////////////////////////////////
volatile UInt64 EthMyMAC = 0;
volatile UInt64 EthSourceMAC = 0x0000;
volatile UInt64 EthDestinationMAC = 0xFFFFFFFFFFFF;
volatile UInt16 EthTypeLen = 0x0800;
//////////////////////////////////////IP////////////////////////////////////////
volatile UInt32 IPMyIP = 0;
volatile UInt32 IPSourceIP = 0;
volatile UInt32 IPDestinationIP = 0xFFFFFFFF;
volatile UInt16 IPProtocol = 0;
volatile UInt16 IPIdentifier = 0x00AA;


//////////////////////////////////////UDP///////////////////////////////////
volatile UInt16 UDPSourcePort = 0;
volatile UInt16 UDPDestinationPort = 0;

//////////////////////////////////////DHCP//////////////////////////////////////
volatile UInt32 DHCP_Magic = 0;
volatile UChar8 DHCP_Last_State = 0;

volatile UInt32 DHCP_XID = 0xFEEF;

volatile UInt32 DHCP_ClientIP = 0;
volatile UInt32 DHCP_YourIP = 0;
volatile UInt32 DHCP_ServerIP = 0;
volatile UInt32 DHCP_GatewayIP = 0;

volatile UInt32 DHCP_DNSIP = 0;
volatile UInt32 DHCP_RouterIP = 0;
volatile UInt32 DHCP_SubnetIP = 0;
volatile UInt64 DHCP_Host = 0;

//////////////////////////////////////OTHER/////////////////////////////////////
volatile UInt16 dummy = 0;


float dutyCycle = 0.5;

//#define CN_INTERRUPT_ROTATE_CONTROL

SInt16 main(void) {
    TRISB = 0xFFFF;
    TRISD = 0x0003;
    TRISE = 0x0100;
    TRISF = 0x0015; //F2 SDI sa input,F3 SDO out,F4 rx in,F5 tx out,F6 SCK out,
    ADPCFG = 0x0000;

    INTCON1 = 0x0000; /*disable nesting interrupt*/
    INTCON2 = 0x0000; //INT1,INT2 //active low

    PIC30F4011UARTInit();
    __delay_ms(2000);
    PIC30F4011PWMInit();
    PIC30F4011PWMStart();
    while (1) {
        __delay_ms(1);

    }

}

SInt16 main22(void) {
    memset(gpsBuf, '\0', gpsBufLen);

    NextRxPacketPointer = ERXST;

    if (PIC30F4011MainInit()) {
        PIC30F4011Led_blank();
    }


    PC_Debug(NextRxPacketPointer, (UInt16*) "\t\t\t\t\t\t\tNextRxPacketPointer is ");

    AppLayerStart();
    while (1);

    UChar8 btmp[16];

    __delay_ms(1000);
    putsUART1("AT\r");
    //    __delay_ms(1000);
    //    putsUART1("AT+CGMM\r");
    __delay_ms(1000);
    putsUART1("AT+CGNSURC=2\r"); //Set URC reporting every 2(1-255) GNSS fix
    //    __delay_ms(1000);
    //    putsUART1("AT+CGNSSEQ=?\r"); //Define the last NMEA sentence that parsed
    //    __delay_ms(1000);
    //    putsUART1("AT+CGNSSEQ=\"RMC\"\r"); //Define the last NMEA sentence that parsed
    __delay_ms(1000);
    putsUART1("AT+CGNSPWR=1\r"); //Turn on GNSS power
    __delay_ms(1000);
    putsUART1("AT\r");
    while (1) {
        //        __delay_ms(1000);
        //        PC_Debug(0x0D0A, (UInt16*) "Sampling..........");
        __delay_ms(100);
        if (gpsMsgFlag == 1) {
            LATDbits.LATD3 = !LATDbits.LATD3;
            putsUART2("\r\n");
            int i = 0;
            UInt16 yyyy = 0;
            UInt16 MM = 0;
            UInt16 dd = 0;
            UInt16 HH = 0;
            UInt16 mm = 0;
            UInt16 ss = 0;
            UInt16 fff = 0;
            UChar8 latitude[] = {'\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0'};
            UChar8 longitude[] = {'\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0'};
            gpsMsgStart += 12;
            if (gpsBuf[gpsMsgStart] == '1') {//valid data
                //flag
                putsUART2("\r\nValid Data >>   ");
            }
            gpsMsgStart += 2;
            memset(btmp, '\0', 16);
            memcpy(btmp, &gpsBuf[gpsMsgStart], 4);
            yyyy = atoi(btmp);
            putsUART2((unsigned int *) btmp);
            putsUART2((unsigned int *) "-");

            gpsMsgStart += 4;
            memset(btmp, '\0', 4);
            memcpy(btmp, &gpsBuf[gpsMsgStart], 2);
            MM = atoi(btmp);
            putsUART2((unsigned int *) btmp);
            putsUART2((unsigned int *) "-");

            gpsMsgStart += 2;
            memset(btmp, '\0', 2);
            memcpy(btmp, &gpsBuf[gpsMsgStart], 2);
            dd = atoi(btmp);
            putsUART2((unsigned int *) btmp);
            putsUART2((unsigned int *) "--");

            gpsMsgStart += 2;
            memset(btmp, '\0', 2);
            memcpy(btmp, &gpsBuf[gpsMsgStart], 2);
            HH = atoi(btmp);
            putsUART2((unsigned int *) btmp);
            putsUART2((unsigned int *) ":");

            gpsMsgStart += 2;
            memset(btmp, '\0', 2);
            memcpy(btmp, &gpsBuf[gpsMsgStart], 2);
            mm = atoi(btmp);
            putsUART2((unsigned int *) btmp);
            putsUART2((unsigned int *) ":");

            gpsMsgStart += 2;
            memset(btmp, '\0', 2);
            memcpy(btmp, &gpsBuf[gpsMsgStart], 2);
            ss = atoi(btmp);
            putsUART2((unsigned int *) btmp);
            putsUART2((unsigned int *) ".");

            gpsMsgStart += 3;
            memset(btmp, '\0', 3);
            memcpy(btmp, &gpsBuf[gpsMsgStart], 3);
            fff = atoi(btmp);
            putsUART2((unsigned int *) btmp);

            gpsMsgStart += 4;
            memset(btmp, '\0', 4);

            //+UGNSINF: 1,1,20170114101027.000,32.726550,51.646957,1587.700,0.44,238
            for (i = 0; gpsBuf[gpsMsgStart] != ','; i++) {
                latitude[i] = gpsBuf[gpsMsgStart++];
            }
            putsUART2((unsigned int *) " Lat  ");
            putsUART2((unsigned int *) latitude);

            gpsMsgStart++;
            for (i = 0; gpsBuf[gpsMsgStart] != ','; i++) {
                longitude[i] = gpsBuf[gpsMsgStart++];
            }
            putsUART2((unsigned int *) " Long ");
            putsUART2((unsigned int *) longitude);
            gpsMsgStart++;






            gpsMsgEnd = 0;
            gpsBufIndex = 0;
            memset(gpsBuf, '\0', gpsBufLen);
            //            putsUART2((unsigned int *) "cleared\r\n");

            gpsMsgFlag = 0;
            U1STAbits.OERR = 0;

        }



    }
    //call stop and finish function
    while (1) {
        PC_Debug(0x0D0A, (UInt16*) "The END..........");
        PIC30F4011Led_blank();
    }
}

SChar8 PIC30F4011MainInit(void) {
    TRISB = 0xFFFF;
    TRISD = 0x0003;
    TRISE = 0x0100;
    TRISF = 0x0015; //F2 SDI sa input,F3 SDO out,F4 rx in,F5 tx out,F6 SCK out,
    ADPCFG = 0x0000;

    INTCON1 = 0x0000; /*disable nesting interrupt*/
    INTCON2 = 0x0000; //INT1,INT2 //active low

    {/*Init*/
        IFS0 = 0x0000; /*Reset INT0IF*/
        IPC0 = 0x0007; /*Set INT0IP<2:0> as High periority*/
        IEC0 = 0x0001; /*Set INT0IE*/
    }


    //    {/*Init*/
    //        IPC4 |= 0x0006; /*Set INT1IP<2:0> as High periority */
    //        IFS1 &= 0xFFFE; /*Reset INT1IF*/
    //        IEC1 |= 0x0001; /*Set INT1IE*/
    //    }
    //    {/*Init*/
    //        IPC5 |= 0x6000; /*Set INT2IP<14:11> as High periority*/
    //        IFS1 &= 0xFF7F; /*Reset INT2IF*/
    //        IEC1 |= 0x0080; /*Set INT2IE*/
    //    }



    if (PIC30F4011UARTInit()) return 1;
    __delay_ms(2000);
    PC_Debug(0x0D0A, (UInt16*) "\r\n\r\n\r\nDevice Started up\r\nInitializing peripherals...\r\n");
    PC_Debug(0x0D0A, (UInt16*) "UART Connection Init...\r\n");


    PC_Debug(0x0D0A, (UInt16*) "SPI Connection Init...\r\n");
    if (PIC30FSPIInit()) return 2;

    while (ENC424Init()); // return 4;
    //
    ENC424DriverConfigurInitRX();

    //    PIC30F4011T23Init();
    //    PIC30F4011ADCInit();
    //    PIC30F4011CNInit();
    return 0; //success
}

SChar8 PIC30F4011T23Init(void) {
    PC_Debug(0x0D0A, (UInt16*) "T23 Init...\r\n");

    //INIT FOR 80000000*62.5nsec=5.00sec

    T2CON = 0x0008; //              32BIT TIMER,Prescaler 1:1,Fosc/4,Continue idle mode

    //    PR3 = 0X0262;//2.5 sec
    //    PR2 = 0X5A00;

    //    PR3 = 0X04C4;//5sec
    //    PR2 = 0XB400;

    //Interrupt on Each 1 sec
    //    PR3 = 0x00F4;
    //    PR2 = 0x2400;


    //Interrupt on Each 1 msec
    PR3 = 0x0000;
    PR2 = 0x7328;

    //Interrupt on Each 10 msec
    //    PR3 = 0X0002;
    //    PR2 = 0X7100;


    //WRITTING...
    TMR3HLD = 0x00; // HIGH;
    TMR2 = 0x00; //LOW;

    //READING...
    //    LOW = TMR2;
    //    HIGH = TMR3HLD;

    //INTERRUPT...
    IEC0 |= 0x0080; //              T3IE
    IFS0 &= 0xFF7F; //              T3IF
    IPC1 |= 0x7000; //             T3IP

    //INTERRUPT...
    //    IEC1 |= 0x0060; //              T5IE
    //    IFS1 &= 0xFFBF; //              T5IF
    //    IPC5 |= 0x0700; //             T5IP


    //enableing...
    T2CON |= 0x8000;

    return 0;
}

SChar8 PIC30F4011ADCInit(void) {
    PC_Debug(0x0D0A, (UInt16*) "ADC Init...\r\n");
    TRISB = 0xFFFF;
    ADCSSL = 0x0000; //Skip scan
    /* ADPCFG -> All ANx are as Analog.*/
    ADPCFG = 0x0000;
    /* ADCON1 Options
     * Continue in IDLE mode ,Integer Data Format , manual starts conversion
     * Simultaneous Sampling all chanels , Sampling Auto,At least one A/D sample/hold amplifier is sampling,
     * A/D conversion is NOT done */
    ADCON1 = 0x20EC;
    /* ADCON2
     * AVSS,AVDD
     * 4Chanels
     * Interrupt at completion each 2 samples/convert sequence// only valid on auto sample auto conversion
     * MuxA,MuxB
     */
    ADCON2 = 0xE305;
    /* ADCON3
     * Autosample time 12TAD, Clock drived from system,
     * conversion clock 32Tcy -> Tcy/2 *(31+1)=1us, need external ref for up to 300Ksps Vdd=3-5 */
    ADCON3 = 0x1F3F;
    /* ADCHS
     * MuxA uses, CH0,CH1,CH2,CH3 -> negative Input Vref-,
     * CH0->AN6,  CH1->AN0,  CH2->AN1,      CH3->AN2 Positive Inputs 
     * MuxB uses, CH0,CH1,CH2,CH3 -> negative Input Vref-,
     * CH0->AN7,  CH1->AN3,  CH2->AN4,      CH3->AN5 Positive Inputs
     */
    ADCHS = 0x0726;
    /* Enable ADC Interrupt */
    //        INTCON1 = 0x8000; // &=0x071E;
    //        IFS0 &= 0xF7FF;
    //        IEC0 |= 0x0800;
    //        IPC2 |= 0x7000;
    /* Enable ADC Module */
    IEC0bits.ADIE = 1;
    IFS0bits.ADIF = 0;
    IPC2bits.ADIP = 7;
    ADCON1 |= 0x8000;
    __delay_us(100);
    //    ADCON1 |= 0x0002;

    //    while (!(ADCON1 & 0x0001));
    //    ADCON1 &= 0x7FFF;//Disabling ADC 
    return 0;
}

SChar8 PIC30F4011Led_blank(void) {

    LATDbits.LATD3 = 1;
    //__delay32(1000000);//1sec
    __delay_ms(1000);
    LATDbits.LATD3 = 0;
    __delay_ms(1000);
    return 0; //success
}

SChar8 PIC30F4011UARTInit(void) {

    //    UInt16 baudrate = (UInt16) (FCY / (16*12500)) - 1; /* 39=(8Mhz/(16*12500))-1   Baud_Rate = Fcy /(16*(baudrate+1))     131607*/
    UInt16 baudrate = 4; //(UInt16) (FCY / (16 * 368500)) - 1; /* 39=(8Mhz/(16*))-1   Baud_Rate = Fcy /(16*(baudrate+1))     */
    UInt16 baudrate2 = 15; //(UInt16) (FCY / (16 * 115200)) - 1; /* 39=(8Mhz/(16*12500))-1   Baud_Rate = Fcy /(16*(baudrate+1))     */

    ConfigIntUART2(UART_RX_INT_DIS & UART_TX_INT_DIS);
    OpenUART2(0x8000, 0x400, baudrate); //conf1, conf2, baudrate);

    //        UInt16 conf1 = UART_EN & UART_RX_TX & UART_DIS_WAKE & UART_DIS_LOOPBACK &
    //                UART_EN_ABAUD & UART_NO_PAR_8BIT & UART_1STOPBIT;//UART_DIS_ABAUD
    //
    //        UInt16 conf2=  UART_TX_PIN_NORMAL & UART_TX_ENABLE &UART_RX_INT_EN &
    //                UART_INT_RX_3_4_FUL & UART_ADR_DETECT_DIS & UART_RX_OVERRUN_CLEAR;


    ConfigIntUART1(UART_RX_INT_EN & UART_TX_INT_DIS);
    OpenUART1(0x8400, 0x480, baudrate2); //conf1, conf2, baudrate);

    return 0; //success
}

SChar8 PIC30F4011CNInit(void) {
    PC_Debug(0x0D0A, (UInt16*) "CN Init...\r\n");

    TRISC = 0xFFFF;
    CNEN1 = 0x0003;
    //CNEN2=0x0000;
    CNPU1 = 0x0003;
    IFS0 &= 0x7FFF; //clear interrupt
    IEC0 |= 0x8000;
    return 0;
}

void __attribute__((interrupt, no_auto_psv)) _CNInterrupt(void) {
    if (PORTCbits.RC13 == 1) {
        PC_Debug(0x0A0D, (UInt16*) "------------->>>>>>>>>>>>>>>>>>CN1 Occured  Status changed.......");

    }

    if (PORTCbits.RC14 == 1) {
        PC_Debug(0x0A0D, (UInt16*) "------------->>>>>>>>>>>>>>>>>>CN0 Occured.......");

    }

    LATDbits.LATD3 = 1;
    __delay_ms(150); //TODO: Remove delay
    LATDbits.LATD3 = 0;

    IFS0 &= 0x7FFF; //clear interrupt
}

void __attribute__((interrupt, no_auto_psv)) _ADCInterrupt(void) {
    //     ADCON1bits.SAMP = 1;
    //        __delay32(12 * 40);
    //        ADCON1bits.SAMP = 0;
    //    PC_Debug(0x0D0A, "ADC sampling...");
    //        IEC0bits.ADIE = 0;
    while (!(ADCON1bits.DONE));
    //        ADCON1 &= 0xFFFD;
    //            ADCON1 &= 0x7FFF;//Disabling ADC

    PC_Debug(ADCBUF5, "Sample 0             ");
    PC_Debug(ADCBUF6, "Sample 1             ");
    PC_Debug(ADCBUF7, "Sample 2             ");
    PC_Debug(ADCBUF1, "Sample 3             ");

    PC_Debug(ADCBUF2, "\r\nSample 4         ");
    PC_Debug(ADCBUF3, "Sample 5         ");
    PC_Debug(ADCBUF0, "Sample 6         ");
    PC_Debug(ADCBUF4, "Sample 7         ");


    PC_Debug(ADCBUF8, "\r\nSample 8   ");
    PC_Debug(ADCBUF9, "Sample 9   ");
    PC_Debug(ADCBUFA, "Sample A   ");
    PC_Debug(ADCBUFB, "Sample B   ");
    PC_Debug(ADCBUFC, "Sample C   ");
    PC_Debug(ADCBUFD, "Sample D   ");
    PC_Debug(ADCBUFE, "Sample E   ");
    PC_Debug(ADCBUFF, "Sample F   ");
    PC_Debug(0x0D0A, "\r\n\r\n");

    IFS0bits.ADIF = 0;

}

void __attribute__((interrupt, no_auto_psv)) _T3Interrupt(void) {
    //WRITTING...
    PC_Debug(0x0D0A, (UInt16*) "T23 trigged...\r\n");
    TMR3HLD = 0x00; // HIGH;
    TMR2 = 0x00; //LOW;
    IFS0 &= 0xFF7F; //              T3IF

    ADCReady = 1;
    //    UChar8 buf[32];
    //    UInt16 offset = 0;
    //    if (!ADCSampleNumber) {
    //        NextTxPacketPointer = ETXDATAST + 42;
    //    }
    //
    //    if ((*bufoffsetPtr) < 32 * 10) {
    //        //                    ADCON1 |=0x0002;
    //        //                    while (!(ADCON1 & 0x0001));
    //        ADCSampleNumber++;
    //        //////////////////////////////////////////////////// ID
    //        bufPtr[(*bufoffsetPtr)++] = ADCSampleNumber;
    //        bufPtr[(*bufoffsetPtr)++] = 0x00;
    //        bufPtr[(*bufoffsetPtr)++] = (UChar8) (EthMyMAC);
    //        bufPtr[(*bufoffsetPtr)++] = (UChar8) (EthMyMAC >> 8);
    //
    //        bufPtr[(*bufoffsetPtr)++] = (UChar8) (EthMyMAC >> 16);
    //        bufPtr[(*bufoffsetPtr)++] = (UChar8) (EthMyMAC >> 24);
    //        bufPtr[(*bufoffsetPtr)++] = (UChar8) (EthMyMAC >> 32);
    //        bufPtr[(*bufoffsetPtr)++] = (UChar8) (EthMyMAC >> 40);
    //        //////////////////////////////////////////////////// TIME
    //        bufPtr[(*bufoffsetPtr)++] = 0; //time;
    //        bufPtr[(*bufoffsetPtr)++] = 0; //time;
    //        bufPtr[(*bufoffsetPtr)++] = 0; //time;
    //        bufPtr[(*bufoffsetPtr)++] = 0; //time;
    //
    //        bufPtr[(*bufoffsetPtr)++] = 0; //time;
    //        bufPtr[(*bufoffsetPtr)++] = 0; //time;
    //        bufPtr[(*bufoffsetPtr)++] = (UChar8) (mSecCounter >> 8); //time;
    //        bufPtr[(*bufoffsetPtr)++] = (UChar8) mSecCounter; //time;
    //        //////////////////////////////////////////////////// DATA
    //        bufPtr[(*bufoffsetPtr)++] = ADCBUF6 >> 8;
    //        bufPtr[(*bufoffsetPtr)++] = (UChar8) ADCBUF6;
    //
    //        bufPtr[(*bufoffsetPtr)++] = ADCBUF0 >> 8;
    //        bufPtr[(*bufoffsetPtr)++] = (UChar8) ADCBUF0;
    //
    //        bufPtr[(*bufoffsetPtr)++] = ADCBUF1 >> 8;
    //        bufPtr[(*bufoffsetPtr)++] = (UChar8) ADCBUF1;
    //
    //        bufPtr[(*bufoffsetPtr)++] = ADCBUF2 >> 8;
    //        bufPtr[(*bufoffsetPtr)++] = (UChar8) ADCBUF2;
    //
    //        bufPtr[(*bufoffsetPtr)++] = ADCBUF7 >> 8;
    //        bufPtr[(*bufoffsetPtr)++] = (UChar8) ADCBUF7;
    //
    //        bufPtr[(*bufoffsetPtr)++] = ADCBUF3 >> 8;
    //        bufPtr[(*bufoffsetPtr)++] = (UChar8) ADCBUF3;
    //
    //        bufPtr[(*bufoffsetPtr)++] = ADCBUF4 >> 8;
    //        bufPtr[(*bufoffsetPtr)++] = (UChar8) ADCBUF4;
    //
    //        bufPtr[(*bufoffsetPtr)++] = ADCBUF5 >> 8;
    //        bufPtr[(*bufoffsetPtr)++] = (UChar8) ADCBUF5;
    //        //PIC30F4011ADCGetData(buf, offset);
    //
    ////        PC_Debug(mSecCounter, (UInt16*) "\t\t\t  ADC samp at milli Sec    ");
    //
    //    }
    ///////////////////////////////////////////////////////
    mSecCounter++;
    //    if (mSecCounter >= 1000) {
    //        mSecCounter = 0;
    //    }


}

void __attribute__((interrupt, no_auto_psv)) _U1RXInterrupt(void) {

    /*
        +UGNSINF: 1,0,19800105235943.262,,,,0.00,0.0,0,,,,,,0,0,,,,,
        +UGNSINF: 1,0,198001052359.262,,,,0.00,0.0,0,,,,,,0,0,,,,,
        +UGNSINF: 1,0,19800105235945.262,,,,0.00,0.0,0,,,,,,0,0,,,,,
        +UGNSINF: 1,0,19800105235946.262,,,,0.00,0.0,0,,,,,,0,0,,,,,
        +UGNSINF: 1,0,19800105235947.261,,,,0.00,0.0,0,,,,,,0,0,,,,,
        +UGNSINF: 1,0,198001052359461,,,,0.00,0.0,0,,,,,,0,0,,,,,
        +UGNSINF: 1,0,19800105235949.261,,,,0.00,0.0,0,,,,,,0,0,,,,,
        +UGNSINF: 1,1,20160903070249.000,32.726555,51.646582,1591.600,0.94,128.6,1,,1.0,1.4,0.9,,10,6,,,43,,
        +UGNSINF: 1,1,20170113153625.000,32.733918,51.642302,167.900,0.96,110.5,1,,3.6,3.8,1.0,,4,3,,,34,,
     */
    IFS0bits.U1RXIF = 0;
    U1STAbits.OERR = 0;
    if (gpsMsgFlag == 1) return;

    int y = 0;
    unsigned char bufo[8];
    memset(bufo, '\0', 8);
    while (DataRdyUART1()) {
        //response
        gpsBuf[gpsBufIndex] = (unsigned char) ReadUART1();
        bufo[y] = gpsBuf[gpsBufIndex];
        gpsBufIndex++;
        y++;
        if (gpsBufIndex >= gpsBufLen - 1) gpsBufIndex = 0;
        if (y >= 8) break;
    }
    if (y != 0)
        putsUART2((unsigned int *) bufo);

    gpsMsgStart = -1;
    int i = 0;
    if (gpsBufIndex > 70)
        for (i = 0; i + 8 < gpsBufIndex - 1; i++)
            if (gpsBuf[i] == '+' && gpsBuf[i + 1] == 'U' && gpsBuf[i + 2] == 'G' && gpsBuf[i + 3] == 'N' && gpsBuf[i + 4] == 'S' &&
                    gpsBuf[i + 5] == 'I' && gpsBuf[i + 6] == 'N' && gpsBuf[i + 7] == 'F' && gpsBuf[i + 8] == ':') {
                gpsMsgStart = i;
                break;
            }

    if (gpsMsgStart == -1)return;

    if (gpsMsgStart + 12 + 22 + 32 < gpsBufIndex - 1)
        gpsMsgFlag = 1;

}

void __attribute__((interrupt, no_auto_psv)) _U2RXInterrupt(void) { //MC right says to MM
    /*  memset(buf, '\0', 16);
      u8 * buf_pointer = (u8*) buf;
      IFS1bits.U2RXIF = 0;
      while (DataRdyUART2()) {
          //response
          (*(buf_pointer)++) = ReadUART2();
      }
      responseRFlag = 1;
      responseR = buf[0]; //second Item is the res
     */
    UChar8 buf[32];
    memset(buf, '\0', 16);
    UChar8 * buf_pointer = buf;
    IFS1bits.U2RXIF = 0;
    while (DataRdyUART2()) {
        //response
        (*(buf_pointer)++) = ReadUART2();
    }
    UInt16 i = 0;
    //    responseR = 0xFFFF;
    while ((i + 1) < 15) {
        if (buf[i] == 0xDA) {
            //            responseR = buf[i + 1];
            break;
        }
        i++;
    }
    //    responseRFlag = 1;

}

//void __attribute__((interrupt, no_auto_psv)) _T5Interrupt(void) {
//
//    fiveSecCounter++;
//    if (fiveSecCounter > 12) {
//        fiveSecCounter = 0;
//    }
//    mSecCounter++;
//    if (mSecCounter >= 1000) {
//        mSecCounter = 0;
//    }
//send data packet
//
//    IFS1 &= 0xFFBF; //              T5IF
//    IFS1 &= 0xFFDF; //              T4IF
//}

//void __attribute__((interrupt, no_auto_psv)) _INT0Interrupt(void) {//SPI INTERRUPT
//
//
//    //    *
//    //        If desired, enable the transmit done and/or
//    //        transmit abort interrupts by setting TXIE and/or
//    //        TXABTIE (EIE<3:2>). Clear TXIF and TXABTIF
//    //        (EIR<3:2>) if they are currently set. To generate
//    //        the interrupt, also set INTIE (EIE<15>).
//    //     *
//    //     *
//    //        Wait for the hardware to clear TXRTS and trigger
//    //        a transmit interrupt, indicating transmission has
//    //        completed.
//    //     *
//    LATDbits.LATD3 = 1;
//    PC_Debug(0x0A0D, (UInt16*) "------------->>>>>>>>>>>>>>>>>>INT0 Occured.......");
//    //    ENC424ResetInterrupt();
//    __delay_ms(100);
//    //    __delay_ms(1000);
//    IFS0 &= 0xFFFE; /*Reset INT0IF*/
//    //    while (1);
//    PC_Debug(0x0A0D, (UInt16*) "\r\n------------->>>>>>>>>>>>>>>>>>INT0 Interrupt flag cleared.......");
//}
//
//void __attribute__((interrupt, no_auto_psv)) _INT1Interrupt(void) {
//
//    LATDbits.LATD3 = 1;
//    PC_Debug(0x0A0D, (UInt16*) "------------->>>>>>>>>>>>>>>>>>INT1 Occured.......");
//    __delay_ms(100);
//    IFS1 &= 0xFFFE; /*Reset INT1IF*/
//    PC_Debug(0x0A0D, (UInt16*) "\r\n------------->>>>>>>>>>>>>>>>>>INT1 Interrupt flag cleared.......");
//
//    //    LATDbits.LATD0 = 0;
//    //    L3G4200DDataAvailable = 1;
//    //    IFS1 &= 0xFFFE; /*Reset INT1IF*/
//    //    while (1);
//}
//
//void __attribute__((interrupt, no_auto_psv)) _INT2Interrupt(void) {
//
//    LATDbits.LATD3 = 0;
//    PC_Debug(0x0A0D, (UInt16*) "------------->>>>>>>>>>>>>>>>>>INT2 Occured.......");
//    __delay_ms(1000);
//    IFS1 &= 0xFF7F; /*Reset INT2IF*/
//    PC_Debug(0x0A0D, (UInt16*) "\r\n------------->>>>>>>>>>>>>>>>>>INT2 Interrupt flag cleared.......");
//
//    //    IFS1 &= 0xFF7F; /*Reset INT2IF*/
//}
//
//void __attribute__((interrupt, no_auto_psv)) _OscillatorFail(void) {
//    LATDbits.LATD3 = 0;
//
//    while (1);
//}
//
//void __attribute__((interrupt, no_auto_psv)) _AddressError(void) {
//    LATDbits.LATD3 = 0;
//
//    while (1);
//}
//
//void __attribute__((interrupt, no_auto_psv))_StackError(void) {
//    LATDbits.LATD3 = 0;
//
//    while (1);
//}
//
//void __attribute__((interrupt, no_auto_psv))_MathError(void) {
//    LATDbits.LATD3 = 0;
//    while (1);
//}


//

SChar8 PIC30F4011PWMInit() {
    LATE = 0x0000;
    TRISE = 0x0100;
    ADPCFG = 0xFFFF; //A2D Port Con, All pins are digital input.
    LATB = 0x0000;
    TRISB = 0xFFFF; //as input

    /************************************************
          Fosc = 4Mhz,PLLx16
          Fcpu = 16MHz,        Tcpu = 62ns
          Fcy  = 16MHz,        Tcy  = 62ns
          Fpwm = 10KHz,        Tpwm = 99.2us

          Tpwm = Tcy*(PTPER+1)*(PTMR Prescale)
     ************************************************/

    PTCON = 0x0000; //prescale 1:1 , 0=free mode,2=up/down mode, Postscale 1:1, off
    //    PTPER = 0x063F; //10KHz //Period value <14:0> ,Lenght of The period of a pulse, at 16KHz
    PTPER = 0x5C1; //20KHz //Period value <14:0> ,Lenght of The period of a pulse, at 29.48KHz
    PTMR = 0x0005; //PWM counts PTMR to PTPER
    PDC1 = (PTPER + 1) * dutyCycle;
    PDC2 = (PTPER + 1) * dutyCycle;
    PDC3 = (PTPER + 1) * dutyCycle;

    /* this line mixed with OVDCON register in BLDC350wStartRotate() function to use PWM control*/
    PWMCON1 = 0x00FF; // 0x00FF is complementry mode, 0x0FFF is independent
    /***********************************************************************************
        PWMCON2:
        1-Updates to the active PDC registers are immediate
        1-Output overrides via the OVDCON register are synchronized to the PWM time base
        0-Updates from duty cycle and period buffer registers are enabled
        PostScaler 1:1  0x0006, 1:8  0x0706, 1:16 0x0F06
     ***********************************************************************************/
    PWMCON2 = 0x0006;
    /**********************************
          Tdead time = DTCON1 * Tcy
     **********************************/
    DTCON1 = 0x0008;

    //    FLTACON=0x000F;
    //     FBORPOR &= 0x0000FF;
    //     FLTAIF=0;
    return 0; // success
}

SChar8 PIC30F4011PWMStart(void) {
    PTCON |= 0x8000; // Enable PWM time base
    return 0; //success
}
//
//SChar8 PIC30F4011PWMStop(void) {
//    PTCON &= 0x7FFF; // disable PWM time base
//    return 0; //success
//}


/**
 SChar8 PIC30F4011ADCGetData(UChar8 * buf, UInt16 * offset) {
    //CH0->AN8,  CH1->AN3,  CH2->AN4,CH3->AN5 Positive Inputs

    //    AD1 = (ADCBUF0 * 0.00489); //CH0
    //    Y1out = (ADCBUF1 * 0.00489); //CH1
    //    X2out = (ADCBUF2 * 0.00489); //CH2          // sample : Xc:2.5  Xr:2.8  Xl:2.1
    //    Y2out = (ADCBUF3 * 0.00489); //CH3

    //    if (ADXL203ConvertAngle(X1out, Y1out, X, Y)) return 1;

    //Counter1msec++;
    ////////////////////////////////////////////////////////////////////////////

    //    ADCON1 |= 0x0002; //starts sampling...
    //    //ADCON1bits.SAMP=1;
    //    __delay32(12);
    //    ADCON1 &= 0xFFFD; //ends sampling and start conversion ...
    //    //ADCON1bits.SAMP=0;
    //    while (!(ADCON1 & 0x0001));
    //    //conversion is done

    buf[(*offset)++] = ADCBUF6 >> 8;
    buf[(*offset)++] = (UChar8) ADCBUF6;

    buf[(*offset)++] = ADCBUF0 >> 8;
    buf[(*offset)++] = (UChar8) ADCBUF0;

    buf[(*offset)++] = ADCBUF1 >> 8;
    buf[(*offset)++] = (UChar8) ADCBUF1;

    buf[(*offset)++] = ADCBUF2 >> 8;
    buf[(*offset)++] = (UChar8) ADCBUF2;

    buf[(*offset)++] = ADCBUF7 >> 8;
    buf[(*offset)++] = (UChar8) ADCBUF7;

    buf[(*offset)++] = ADCBUF3 >> 8;
    buf[(*offset)++] = (UChar8) ADCBUF3;

    buf[(*offset)++] = ADCBUF4 >> 8;
    buf[(*offset)++] = (UChar8) ADCBUF4;

    buf[(*offset)++] = ADCBUF5 >> 8;
    buf[(*offset)++] = (UChar8) ADCBUF5;

    return 0; //success
}

 */