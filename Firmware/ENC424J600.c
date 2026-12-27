
#include "ENC424J600.h"

SChar8 ENC424Init() {


    PC_Debug(0x0D0A, (UInt16*) "\r\n-------->>>>Ethernet device startup...\r\n");
    if (ENC424DriverStartup()) return -3;


    PC_Debug(0x0D0A, (UInt16*) "\r\n-------->>>>Ethernet device Init...\r\n");
    if (ENC424DriverInit()) return -4;

    //    UInt16 ret = 0;
    //    while ((ret & 0x0100) != 0x0100) {
    //        ENC424ReadESTAT(&ret);
    //        __delay_ms(500);
    //    }
    //    ENC424ReadTXSTAT(&ret);

    UInt16 ret = 0;
#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "\r\n--->>> Checking ESTAT....\r\n");
#endif

    ENC424ReadESTAT(&ret);

#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "\r\n--->>> Checking MAC Address....\r\n");
#endif
    UInt64 tmp;
    ENC424ReadMACAddress(&tmp);
    EthMyMAC = tmp;
    PC_Debug((UInt16) (EthMyMAC >> 32), (UInt16*) "--->>> MAC Address3 is ");
    PC_Debug((UInt16) (EthMyMAC >> 16), (UInt16*) "--->>> MAC Address2 is ");
    PC_Debug((UInt16) EthMyMAC, (UInt16*) "--->>> MAC Address1 is ");
    PC_Debug(0x0D0A, (UInt16*) "\r\n\r\n");
    //    NextPacketPointer = ERXST;

    __delay_ms(5000); //need to wait before read

    return 0;
}

SChar8 ENC424ResetInterrupt() {

    return ENC424DriverResetInterrupt();
}

//SChar8 ENC424FlowControll() {
//    //FCDISABLE 1110 0000 Disables flow control (sets ECON1<7:6> = 00)
//    //FCSINGLE 1110 0010 Transmits a single pause frame (sets ECON1<7:6> = 01)
//    //FCMULTIPLE 1110 0100 Enables flow control with periodic pause frames (sets ECON1<7:6> = 10)
//    //FCCLEAR 1110 0110 Terminates flow control with a final pause frame (sets ECON1<7:6> = 11)
//
//    return 0;
//
//}

SChar8 ENC424ReceivedPacket(UChar8 * Buf, UInt16* Len) {

    //        __delay_ms(1000);
    //    PC_Debug(0x0D0A, (UInt16*) "Received Buff ..........");
    //    PC_Debug_Buffer((UChar8*) EthernetReceivedBuff, 512);
    return ENC424ReadSRAM_RXPacket(Buf, Len);
}

SChar8 ENC424ReadSRAM_RXAllPacket(UChar8 * Buf, UInt16* Len) {
    /*
         To retrieve a packet from the buffer:
         1. Verify that a packet is waiting by ensuring that
         the PKTCNT<7:0> bits are non-zero or that
         PKTIF (EIR<6>) is set.

     */
    UInt16 retLl = 0, cnt = 0, i = 0;
    ENC424ReadESTAT(&cnt);
    cnt &= 0x00FF;
    //
    //    if (!(cnt & 0x4000) || (cnt & 0x2000) || !(cnt & 0x1000) || !(cnt & 0x0100)) {
    //        PC_Debug(0x0d0a, (UInt16*) "\t\t\tDevice is busy or no Link.");
    //        return 0;
    //    }
    //    if (cnt & 0x8000) {
    //        ENC424ReadEIR(&retLl);
    //        if ((retLl & 0x0002) || (retLl & 0x0800)) {//An RX packet was dropped ,,,, PHY link is changed...
    //            PC_Debug(0x0d0a, (UInt16*) "\t\t\tRx packet was dropped or no link"); //reset interrupt
    //            __delay_us(100);
    //            return 0;
    //        }
    //    }

    PC_Debug(cnt, (UInt16*) "\t\t\t Count of received frames ");


    *Len = 0;
    while (i < cnt) {
#ifdef ENC_DEBUG
        PC_Debug(NextRxPacketPointer, (UInt16*) "\tSetting ERXRDPT by ");
#endif
        ENC424VWWriteSRAM_RXBufReadPT(NextRxPacketPointer);
        ENC424VWReadSRAM_RXBufReadPT(&retLl);
#ifdef ENC_DEBUG
        PC_Debug(retLl, (UInt16*) "Reading ERXRDPT if is equal to the value is set ... ");
        //    __delay_us(1000);
        PC_Debug(0x0D0A, (UInt16*) "Read 8 byte,RSV & NextPacketPointer");
#endif
        ENC424VWReadSRAM_ERXDATA(Buf, 8);

        PC_Debug_Buffer(Buf, 8);

        retLl = ((UInt16) (Buf[1] << 8) | Buf[0]);
        if (retLl == 0 && ERXST != 0) {
            PC_Debug(0x0D0A, (UInt16*) "Read Error...NextPointer is in Zero address.No packet exists...");
            //            ENC424ReadRXALLBuffer();
            break;
        } else if (retLl > ERXND) {
            PC_Debug(0x0D0A, (UInt16*) "Read Error...Invalid Address read...NextPointer is greater than ERXND");
            //            ENC424ReadRXALLBuffer();
            return -3;
        }
        if ((Buf[6] & 0x80) != 0) {
            PC_Debug(Buf[6], (UInt16*) "\t\tRead Error...Invalid Packet...RSV[4]<7> is not zero.\t\t");
        }
        if (Buf[7] != 0) {//RSV[5] should be zero.
            PC_Debug(0x0D0A, (UInt16*) "Read Error...Invalid Packet...RSV[5] should be zero.");
        }
        UInt16 RecByteCount = (UInt16) (((UInt16) Buf[3]) << 8) | (Buf[2]);
        if (RecByteCount > REC_BUFLEN) {
            PC_Debug(RecByteCount, (UInt16*) "\t\tRead Error...Very LARG Frame Count ....\r\n\t\t\tPacket Aboarted...");
            //            ENC424ReadRXALLBuffer();
            return -3;
        } else if (!(retLl == NextRxPacketPointer + RecByteCount + 8 || retLl == NextRxPacketPointer + RecByteCount + 8 + 1)) {//when start of frame in odd address,there is a zero byte to be even address
            PC_Debug(RecByteCount, (UInt16*) "\t\tRead Error...NextRxPacketPointer is not valid.");
            //            ENC424ReadRXALLBuffer();
            return -3;
        }
        if (*Len + RecByteCount + 8 > REC_BUFLEN || RecByteCount == 0) {
            PC_Debug(RecByteCount, (UInt16*) "\t\tBuff is Full....\r\n\t\t\tReading Aboarted.will try later...");
            break;
        }

        if (!((Buf[4] & 0x20) || (Buf[4] & 0x10) || (Buf[4] & 0x01))) {
            PC_Debug(0x0D0A, (UInt16*) "\t\tSVC Frame  Flag");
        }
        if (RecByteCount < 0x40) {//64 byte
            PC_Debug(RecByteCount, (UInt16*) "\t\tToo Small Frame Len....\r\n\t\t\tFrame Aboarted...");
            i++;
            NextRxPacketPointer = retLl;
            PC_Debug(NextRxPacketPointer, (UInt16*) "R NextPacketPointer is in ");
            continue;
        }
        //TODO:     Checking CRC ERROR too.
        if (!(Buf[4] & 0x80) || (Buf[4] & 0x10)) {//CRC ERROR
            PC_Debug(0x0D0A, (UInt16*) "\t\tReceived Not Ok Or CRC Error\t\t");
            continue;
        }
#ifdef ENC_DEBUG
        PC_Debug(0x0D0A, (UInt16*) "\t\tReceived Ok\t\t");
        PC_Debug(RecByteCount, (UInt16*) "\t\tFrame Len is \t\t");
#endif
        ENC424VWWriteSRAM_RXBufReadPT(NextRxPacketPointer + 8); //TEST IT

        NextRxPacketPointer = retLl;
#ifdef ENC_DEBUG
        PC_Debug(NextRxPacketPointer, (UInt16*) "R NextPacketPointer is in ");

        PC_Debug(0x0D0A, (UInt16*) "\t\tReading Frame ");
#endif
        ENC424VWReadSRAM_ERXDATA(&Buf[8], RecByteCount);

        retLl -= 2;
        if (NextRxPacketPointer - 2 < ERXST)
            retLl = ERXND - 1;
#ifdef ENC_DEBUG
        PC_Debug(retLl, (UInt16*) "\t\tSetting ERXTAIL   ");
#endif
        ENC424DriverWriteCtrlRegBanked16Bit(0x00, UbSFR_ERXTAILL, retLl);

#ifdef ENC_DEBUG
        PC_Debug(0x0D0A, (UInt16*) "\t\t\tDecrements PKTCNT");
#endif
        ENC424DriverPacketCountDecrement();
        __delay_us(25);
        PC_Debug(i + 1, (UInt16*) "\tReceived Buff is .......... #");
        PC_Debug_Buffer((UChar8*) Buf, RecByteCount + 8);
        Buf += RecByteCount + 8;

        *Len += RecByteCount + 8;
        i++;
    }
#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "\tFinished Read Received Packet");
#endif
    //    if (!((Buf[4] & 0x20) || (Buf[4] & 0x10) || (Buf[4] & 0x01))) {

    return i;
}

SChar8 ENC424ReadSRAM_RXPacket(UChar8 * Buf, UInt16* Len) {
    ////////////////////////////////////////////////////////////////////////////
    //    Sample :
    //    PC_Debug(0x0D0A, (UInt16*) "W Setting ERXST Reg...");
    //    PIC30FSPIWriteTwoByte(0x40 | UbSFR_ERXSTL, ERXST);
    //
    //    PC_Debug(0x0D0A, (UInt16*) "W Setting ERXTAIL by 0x5FFE");
    //    PIC30FSPIWriteTwoByte(0x40 | UbSFR_ERXSTL, ERXTAIL);
    //
    //    PC_Debug(0x0D0A, (UInt16*) "\t\t\t\tWrite to ERXWRPT....");
    //    PIC30FSPIWriteTwoByte(0x70, ERXST); //write
    //    PC_Debug(0x0D0A, (UInt16*) "\t\t\t\tRead from ERXWRPT....");
    //    PIC30FSPIReadNByte(0x72, buff, 2); //read
    //
    //    for (i = 0; i < 0x015A; i++) {
    //        buff[i] = (UChar8) i + 50;
    //    }
    //    PC_Debug(0x0D0A, (UInt16*) "\t\t\t\tWrite to ERXDATA....");
    //    PIC30FSPIWriteNByte(0x2E, buff, 0x015D); //write to RX
    //
    //    PC_Debug(0x0D0A, (UInt16*) "\t\t\t\tWrite to ERXRDPT....");
    //    PIC30FSPIWriteTwoByte(0x64, ERXST); //write
    //    PC_Debug(0x0D0A, (UInt16*) "\t\t\t\tRead from ERXRDPT....");
    //    PIC30FSPIReadNByte(0x66, buff, 2); //read
    //
    //    memset(buff, '\0', 0x015D);
    //    PC_Debug(0x0D0A, (UInt16*) "\t\t\t\tRead from ERXDATA....");
    //    PIC30FSPIReadNByte(0x2C, buff, 0x015D); //Read from RX
    ////////////////////////////////////////////////////////////////////////////
    /*
            To retrieve a packet from the buffer:
            1. Verify that a packet is waiting by ensuring that
            the PKTCNT<7:0> bits are non-zero or that
            PKTIF (EIR<6>) is set.

     */
    UInt16 retLl = 0; //, retHh = 0;
#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "\t\t\t\t\tReading ESTAT.");
#endif

    ENC424ReadESTAT(&retLl);

#ifdef ENC_DEBUG
    PC_Debug((UChar8) retLl, (UInt16*) "\t\t\tany packet is to read (ESTAT)? ");
#endif
    if (!(retLl & 0x00ff)) {
        PC_Debug((UChar8) retLl, (UInt16*) "\t\t\tNo received packet exist.");
        return -1;
    }
    /*
            2. Begin reading at address pointed to by the
            application variable, NextPacketPointer
            (see Section 9.2.1 “Configuring Packet
            Reception”).
            3. Read the first two bytes of the packet, which are
            the address of the next packet and write to
            NextPacketPointer.

     */
#ifdef ENC_DEBUG
    PC_Debug(NextRxPacketPointer, (UInt16*) "\tSetting ERXRDPT by ");
#endif
    ENC424VWWriteSRAM_RXBufReadPT(NextRxPacketPointer);
    ENC424VWReadSRAM_RXBufReadPT(&retLl);
#ifdef ENC_DEBUG
    PC_Debug(retLl, (UInt16*) "Reading ERXRDPT if is equal to ERXST ... ");
    //    __delay_us(1000);
    PC_Debug(0x0D0A, (UInt16*) "Read 8 byte,RSV & NextPacketPointer");
#endif
    ENC424VWReadSRAM_ERXDATA(Buf, 8);

    if ((Buf[6] & 0x80) != 0) {
        PC_Debug(Buf[6], (UInt16*) "\t\tInvalid Read...RSV[4]<7> is not zero.\t\t");
        return -3;
    }
    if (Buf[7] != 0) {//RSV[5] should be zero.
        PC_Debug(0x0D0A, (UInt16*) "Invalid read...RSV[5] should be zero.");
        return -3;
    }
    retLl = ((UInt16) (Buf[1] << 8) | Buf[0]);
    if (retLl > ERXND) {
        PC_Debug(0x0D0A, (UInt16*) "Invalid Address read...NextPointer is greater than ERXND");
        return -3;
    }
    if (retLl == 0) {
        PC_Debug(0x0D0A, (UInt16*) "NextPointer is in Zero address.");
    }

    /*
            4. Read the next six bytes, which are the Receive
            Status Vector (RSV).
     */
    //    UInt16 Count = (UInt16) (((UInt16) Buf[3]) << 8) | (Buf[4]);
    UInt16 Count = (UInt16) (((UInt16) Buf[3]) << 8) | (Buf[2]);

    //    if (Count > ERXND) {
    if (Count > REC_BUFLEN) {
        PC_Debug(Count, (UInt16*) "\t\tVery LARG Frame Count....\r\n\t\t\tPacket Aboarted...");
        return -3;

    }
    if (Count < 0x40) {//64 byte
        PC_Debug(Count, (UInt16*) "\t\tToo Small Frame Count....\r\n\t\t\tPacket Aboarted...");
        return -3;
    }
#ifdef ENC_DEBUG
    PC_Debug(Count, (UInt16*) "\t\tFrame Count is \t\t");
#endif
    ENC424VWWriteSRAM_RXBufReadPT(NextRxPacketPointer + 8); //TEST IT
    /*
            5. Read the Ethernet frame. The number of bytes
            to be read is indicated by the received byte
            count in the RSV read during step 4.

     */
#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "\t\tReading Frame ");
#endif
    ENC424VWReadSRAM_ERXDATA(&Buf[8], Count);

    if (!((Buf[4] & 0x20) || (Buf[4] & 0x10) || (Buf[4] & 0x01))) {
        PC_Debug(0x0D0A, (UInt16*) "\t\tSVC Frame  Flag");
    }

    /*
            6. As the frame is read and processed, incremental
            amounts of memory buffer can be freed up by
            updating the ERXTAIL Pointer value to the point
            where the packet has been processed, taking
            care to wrap back at the end of the received
            memory buffer. Once the whole frame has been
            processed, the final value of ERXTAIL should be
            equal to (NextPacketPointer – 2).

     */
    NextRxPacketPointer = retLl;
#ifdef ENC_DEBUG
    PC_Debug(NextRxPacketPointer, (UInt16*) "R NextPacketPointer is in ");

    PC_Debug(0x0D0A, (UInt16*) "\t\tSetting ERXTAIL");
#endif
    if (NextRxPacketPointer - 2 < ERXST)
        retLl = ERXND - 1;
    ENC424DriverWriteCtrlRegBanked16Bit(0x00, UbSFR_ERXTAILL, retLl);
    /*
            7. Set PKTDEC (ECON1<8>) to decrement the
            PKTCNT bits. PKTDEC is automatically cleared
            by hardware if PKTCNT decrements to zero.
     */
#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "\t\t\tDecrements PKTCNT");
#endif
    ENC424DriverPacketCountDecrement();

    __delay_us(25);
    PC_Debug(0x0D0A, (UInt16*) "\tReceived Buff is..........");
    PC_Debug_Buffer((UChar8*) Buf, Count + 8);
#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "\tFinished Read Received Packet");
#endif

    //    if (!((Buf[4] & 0x20) || (Buf[4] & 0x10) || (Buf[4] & 0x01))) {
    *Len = Count + 8;

    return 0;
    //    } else {
    //        *Len = 0;
    //        return -1;
    //    }
}

SChar8 ENC424ChangeRXConfig(UInt16 RxFilter, UInt16 IsPassAllEnable) {
#ifdef ENC_DEBUG
    UChar8 retL = 0, retH = 0;
    UInt16 retVal = 0;
#endif
    PC_Debug(0x0D0A, (UInt16*) "ChangeRxConfig");

    ENC424DriverDisableRX();

    //    return 0;
#ifdef ENC_DEBUG
    PC_Debug(RxFilter, (UInt16*) "W Configuring ERXFCON(Receive Filter) by ..."); //0x005F
#endif
    //clear the RXEN bit prior to changing any receive filter settings.
    ENC424DriverBitClearBanked(0x01, UbSFR_ERXFCONL, ~((UChar8) RxFilter));
    ENC424DriverBitClearBanked(0x01, UbSFR_ERXFCONH, ~((UChar8) RxFilter >> 8));

    ENC424DriverBitSetBanked(0x01, UbSFR_ERXFCONL, ((UChar8) RxFilter));
    ENC424DriverBitSetBanked(0x01, UbSFR_ERXFCONH, ((UChar8) RxFilter >> 8));

#ifdef ENC_DEBUG
    ENC424DriverReadCtrlRegBanked8Bit(0x01, UbSFR_ERXFCONL, &retL);
    ENC424DriverReadCtrlRegBanked8Bit(0x01, UbSFR_ERXFCONH, &retH);
    retVal = (UInt16) retH << 8 | retL;
    PC_Debug(retVal, (UInt16*) "Read ERXFCON ");
    PC_Debug(0x0D0A, (UInt16*) "\r\n");
#endif

    if (IsPassAllEnable) {
        PC_Debug(0x0D0A, (UInt16*) "W Configuring MACON1 by 0x000F to pass all frame...");
        ENC424DriverWriteCtrlRegBanked8Bit(0x02, UbSFR_MACON1L, 0x0F); //0x1x for loop back
        ENC424DriverWriteCtrlRegBanked8Bit(0x02, UbSFR_MACON1H, 0x00);
    } else {
        PC_Debug(0x0D0A, (UInt16*) "W Configuring MACON1 by 0x000D to discard control frames...");
        ENC424DriverWriteCtrlRegBanked8Bit(0x02, UbSFR_MACON1L, 0x0D);
        ENC424DriverWriteCtrlRegBanked8Bit(0x02, UbSFR_MACON1H, 0x00);
    }
    ENC424DriverResetPHY();

    ENC424ResetRXBuffer();

    return 0;
}

SChar8 ENC424ReadRXALLBuffer() {
    UChar8 BuF[256];
    UInt16 i = 0;
    UInt16 next = ERXST;

    ENC424DriverDisableRX();
    ENC424DriverDisableInterrupt();
    __delay_us(1000);



    UInt16 rxsize = (ERXND + 1 - ERXST) / 256;
    while (i < rxsize) {//TODO: +1 added need to test
        PC_Debug(next, (UInt16*) "\tSetting ERXRDPT by ");
        ENC424VWWriteSRAM_RXBufReadPT(next);
        memset(BuF, '\0', 256);
        ENC424VWReadSRAM_ERXDATA(BuF, 256);
        PC_Debug(i + 1, (UInt16*) "Read 256 byte of RX buff  #");
        PC_Debug_Buffer(BuF, 256);
        PC_Debug(0x0D0A, (UInt16*) "\r\n");
        next += 256;
        i++;
    }
    ENC424DriverEnableInterrupt();
    ENC424DriverEnableRX();

    return 0;
}

SChar8 ENC424ResetRXBuffer() {
    UChar8 BuF[256];
    UInt16 i = 0;

    memset(BuF, '\0', 256);

    ENC424DriverDisableRX();
    __delay_us(500);
    ENC424DriverDisableInterrupt();

    PC_Debug(0x0D0A, (UInt16*) "\t\t\tZero ing rx buff...");
#ifdef ENC_DEBUG
    PC_Debug(ERXST, (UInt16*) "\t\t\tSetting ERXRDPT by ");
#endif
    ENC424VWWriteSRAM_RXBufReadPT(ERXST);

    UInt16 rxsize = (ERXND + 1 - ERXST) / 256;
    for (i = 0; i <= rxsize + 1; i++)
        ENC424VWWriteSRAM_ERXDATA(BuF, 256);

    NextRxPacketPointer = ERXST;
#ifdef ENC_DEBUG
    PC_Debug(ERXST, (UInt16*) "\t\t\tSetting ERXRDPT by ");
#endif
    ENC424VWWriteSRAM_RXBufReadPT(ERXST);

    ENC424DriverWriteCtrlRegBanked16Bit(0x00, UbSFR_ERXTAILL, ERXND - 1);

    __delay_us(500);
    i = 0;
    ENC424ReadESTAT(&i);
    i &= 0x00FF;

    while (i--)
        ENC424DriverPacketCountDecrement();
    __delay_us(50000);

    ENC424DriverEnableInterrupt();
    ENC424DriverEnableRX();

    return 0;

}

SChar8 ENC424SendPacketToSRAM(UInt16 TxPointer, UChar8 * Buf, UInt16 Len) {

    return ENC424WriteToTXSRAM(TxPointer, Buf, Len);
}

SChar8 ENC424Transmit(UInt16 TxPointer, UInt16* Len) {

    UInt16 ret = 0;

    ENC424ActiveTX(TxPointer, *Len);
    ENC424ReadTXSTAT(&ret);
    ENC424TransmitedByteCount(Len);

    PC_Debug(*Len, (UInt16*) "\t\t\t\tTX Done...");

#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "\r\n\r\n");
#endif
    __delay_us(500);

    return 0;
}

SChar8 ENC424WriteToTXSRAM(UInt16 TxPointer, UChar8* Buf, UInt16 BufLen) {//4KB for TX buf
    PC_Debug(0x0D0A, (UInt16*) "WriteToTXSRAM");
    ////////////////////////////////////////////////////////////////////////////////
    //    Sample :
    //    PC_Debug(0x0D0A, (UInt16*) "\t\t\t\tWrite to EGPWRPT....");
    //    PIC30FSPIWriteTwoByte(0x6C, ETXST); //write egpwrpt
    //    PC_Debug(0x0D0A, (UInt16*) "\t\t\t\tRead from EGPWRPT....");
    //    PIC30FSPIReadNByte(0x6E, buff, 2); //read egpwrpt
    //
    //    PC_Debug(0x0D0A, (UInt16*) "Setting ETXST Reg...");
    //    PIC30FSPIWriteTwoByte(0x40 | UbSFR_ETXSTL, ETXST);
    //
    //    PC_Debug(0x0D0A, (UInt16*) "Setting ETXLEN Reg...");
    //    PIC30FSPIWriteTwoByte(0x40 | UbSFR_ETXLENL, 0x015A);
    //    for (i = 0; i < 0x015A; i++) {
    //        buff[i] = (UChar8) i;
    //    }
    //    PC_Debug(0x0D0A, (UInt16*) "\t\t\t\tWrite to EGPDATA--> TX....");
    //    PIC30FSPIWriteNByte(0x2A, buff, 0x015D); //write to TX
    //
    //    PC_Debug(0x0D0A, (UInt16*) "\t\t\t\tWrite to EGPRDPT....");
    //    PIC30FSPIWriteTwoByte(0x60, ETXST); //write
    //    PC_Debug(0x0D0A, (UInt16*) "\t\t\t\tRead from EGPRDPT....");
    //    PIC30FSPIReadNByte(0x62, buff, 2); //read
    //
    //
    //    memset(buff, '\0', 0x015D);
    //    PC_Debug(0x0D0A, (UInt16*) "\t\t\t\tRead from EGPDATA--> TX....");
    //    PIC30FSPIReadNByte(0x28, buff, 0x015A); //Read from TX
    ////////////////////////////////////////////////////////////////////////////////
    if (TxPointer + BufLen > ETXND) {
        PC_Debug(TxPointer + BufLen, (UInt16*) "\t\tTX Buff is Full... ");
        return -1;
    }


    /*
     *      Transmiting
     *
            While transmission is active (TXRTS is set), it is recommended
            that ETXST and ETXLEN, as well as the
            TXMAC bit (ECON2<13>), not be modified.

            To transmit a packet:
            1. Initialize the MAC as described in Section 8.6
            “MAC Initialization”.
            2. If desired, enable the transmit done and/or
            transmit abort interrupts
            3. Copy the packet to the SRAM buffer.
     */
#ifdef ENC_DEBUG
    PC_Debug(TxPointer, (UInt16*) "\t\tSetting (EGPWRPT) -->> ");
#endif

    ENC424VWWriteSRAM_GeneralBufWritePT(TxPointer);

#ifdef ENC_DEBUG
    UInt16 retVal = 0;
    ENC424VWReadSRAM_GeneralBufWritePT(&retVal);
    PC_Debug(retVal, (UInt16*) "\t\tRead GPWritePT --<< ");
#endif


    ENC424VWWriteSRAM_EGPDATA(Buf, BufLen);
    NextTxPacketPointer += BufLen;

    PC_Debug_Buffer((UChar8*) Buf, BufLen);
    PC_Debug(BufLen, (UInt16*) "Buffer is uploaded..........");
#ifdef ENC_DEBUG
#endif


    //    PC_Debug(ETXST, (UInt16*) "\t\tSetting (EGPRDPT) -->> ");
    //    ENC424VWWriteSRAM_GeneralBufReadPT(ETXST); //OR  ENC424DriverWriteSRAM_GeneralBufWritePT
    //    retL = 0, retH = 0;
    //    ENC424VWReadSRAM_GeneralBufReadPT(&retVal); //OR  ENC424DriverWriteSRAM_GeneralBufWritePT
    //    PC_Debug(retVal, (UInt16*) "\t\tRead GPReadPT --<< ");
    //
    //    PC_Debug(0x0D0A, (UInt16*) "\t\tRead GPDATA --<< ");
    //    memset(Buf, '\0', BufLen);
    //    ENC424VWReadSRAM_EGPDATA(Buf, BufLen);

    //TODO: Control the pointer be in the range, pointer increament logic

    return 0;
}

SChar8 ENC424ActiveTX(UInt16 TxPointer, UInt16 TxLen) {

    UChar8 retL = 0, retH = 0;
    /*
           4. Program ETXST to the start address of the
           packet.
     */
#ifdef ENC_DEBUG
    PC_Debug(TxPointer, (UInt16*) "\t\tSetting ETXST Reg...");
#endif

    ENC424DriverWriteCtrlRegBanked16Bit(0x00, UbSFR_ETXSTL, TxPointer);

#ifdef ENC_DEBUG
    ENC424DriverReadCtrlRegBanked8Bit(0x00, UbSFR_ETXSTL, &retL);
    ENC424DriverReadCtrlRegBanked8Bit(0x00, UbSFR_ETXSTH, &retH);
    PC_Debug((retH << 8) | retL, (UInt16*) "\t\tRead ETXST Reg...");
#endif


    /*
            5. Program ETXLEN with the length of data copied
            to the memory.
     */
#ifdef ENC_DEBUG
    PC_Debug(TxLen, (UInt16*) "\t\tSetting ETXLEN Reg...");
#endif
    ENC424DriverWriteCtrlRegBanked16Bit(0x00, UbSFR_ETXLENL, TxLen);

#ifdef ENC_DEBUG
    ENC424DriverReadCtrlRegBanked8Bit(0x00, UbSFR_ETXLENL, &retL);
    ENC424DriverReadCtrlRegBanked8Bit(0x00, UbSFR_ETXLENH, &retH);
    PC_Debug((retH << 8) | retL, (UInt16*) "\t\tRead ETXLEN Reg...");
#endif
    /*
     * Transmiting
            6. Set the TXRTS bit to initiate transmission.
     */

    PC_Debug(0x0D0A, (UInt16*) "Activatig TX");
    UInt16 retVal = 0;
    retH = 0, retL = 0;

    ENC424DriverEnableTX();
    __delay_us(200);
    /*
             7. Wait for the hardware to clear TXRTS and trigger
             a transmit interrupt, indicating transmission has
             completed.
     */
    do {
        //        PC_Debug(0x0D0A, (UInt16*) "TXRTS not cleared");
        __delay_us(100);
        //        ENC424DriverReadCtrlRegBanked8Bit(0x00, UbSFR_ECON1L, & retVal);
        retVal = 0, retH = retL = 0;
        ENC424DriverReadCtrlRegBanked8Bit(0x00, UbSFR_ECON1L, & retL);

#ifdef ENC_DEBUG
        ENC424DriverReadCtrlRegBanked8Bit(0x00, UbSFR_ECON1H, & retH);
        retVal = (UInt16) (retH << 8) | retL;
        PC_Debug(retVal, (UInt16*) "R ECON1");
#endif

    } while ((retL & 0x02) != 0x00); //while (TXRTS!=0);


    PC_Debug(0x0D0A, (UInt16*) "TXRTS was cleared\r\n");

    return 0;
}

SChar8 ENC424ReadTXSTAT(UInt16* RetVal) {

    UInt16 ret = 0;
    UChar8 retH = 0, retL = 0;
    /*
     * Transmiting
            8. Read the ETXSTAT register for status information
            as described in the next section.
     */
    ret = retH = retL = 0;
    ENC424DriverReadCtrlRegBanked8Bit(0x00, UbSFR_ETXSTATL, & retL);
    ENC424DriverReadCtrlRegBanked8Bit(0x00, UbSFR_ETXSTATH, & retH);
    ret = (UInt16) (retH << 8) | retL;
    ret &= 0x079F; //Ignore read<15:11>,<6:5>
#ifdef ENC_DEBUG
    PC_Debug(ret, (UInt16*) "R ETXSTAT ");

    //    PC_Debug(0x0D0A, (UInt16*) "(N1):        Applicable in Half-Duplex mode only; collisions and deferrals are not possible in Full-Duplex mode");
    //    if (ret & 0x0400)//== 0x0400
    //        PC_Debug(0x0D0A, (UInt16*) "R ETXSTAT<10>(N1)      LATECOL, A collision occurred.");
    //    else
    //        PC_Debug(0x0D0A, (UInt16*) "R ETXSTAT<10>(N1)      LATECOL, No collision occurred.");
    //
    //    if (ret & 0x0200)
    //        PC_Debug(0x0D0A, (UInt16*) "R ETXSTAT<9>(N1)       MAXCOL,MACLCONL + 1 collisions occurred.");
    //    else
    //        PC_Debug(0x0D0A, (UInt16*) "R ETXSTAT<9>(N1)       MAXCOL,MACLCONL or less collisions occurred while transmitting the last");
    //
    //    if (ret & 0x0100)
    //        PC_Debug(0x0D0A, (UInt16*) "R ETXSTAT<8>(N1)       EXDEFER,medium was busy with traffic from other nodes for more than 24,288 bit times");
    //    else
    //        PC_Debug(0x0D0A, (UInt16*) "R ETXSTAT<8>(N1)       EXDEFER,The MAC deferred for less than 24,288 bit times");
    //
    //    if (ret & 0x0080)
    //        PC_Debug(0x0D0A, (UInt16*) "R ETXSTAT<7>(N1)       DEFER,The medium was busy with traffic from other nodes, so the MAC was forced to temporarily defer transmission of the last packet.");
    //    else
    //        PC_Debug(0x0D0A, (UInt16*) "R ETXSTAT<7>(N1)       DEFER,No transmit deferral or an excessive deferral occurred");

    if (ret & 0x0010)
        PC_Debug(0x0D0A, (UInt16*) "\t\t\tR ETXSTAT<4>           CRCBAD,FCS is not correct"); //the FCS field of the last packet transmitted did not match.");
    else
        PC_Debug(0x0D0A, (UInt16*) "\t\t\tR ETXSTAT<4>           CRCBAD,FCS is correct"); //The FCS field of the last packet transmitted was correct");
#endif

    //    PC_Debug(ret & 0x000F, (UInt16*) "R ETXSTAT<3:0>(N1)    COLCNT,Transmit Collision Count");

    *RetVal = ret;

    return 0;
}

SChar8 ENC424TransmitedByteCount(UInt16* RetVal) {
    UInt16 ret = 0;
    UChar8 retH = 0, retL = 0;
    ENC424DriverReadCtrlRegBanked8Bit(0x00, UbSFR_ETXWIREL, & retL);
    ENC424DriverReadCtrlRegBanked8Bit(0x00, UbSFR_ETXWIREH, & retH);
    ret = (UInt16) (retH << 8) | retL;

#ifdef ENC_DEBUG
    PC_Debug(ret, (UInt16*) "\t\t ETXWIRE, Transmit Byte count ");
#endif

    *RetVal = ret;

    return 0;
}

SChar8 ENC424ReadEIR(UInt16* RetVal) {
    UChar8 retL = 0, retH = 0;

    ENC424DriverReadCtrlRegBanked8Bit(0x02, UbSFR_EIRL, &retL);
    ENC424DriverReadCtrlRegBanked8Bit(0x02, UbSFR_EIRH, &retH);
    UInt16 eir = (UInt16) retH << 8 | retL;
#ifdef ENC_DEBUG
    PC_Debug(eir, (UInt16*) "Read EIR ");


    if (eir & 0x0800)
        PC_Debug(0x0D0A, (UInt16*) "\t\t\tR EIR<11>       PHY Link Status Changed");
    if (eir & 0x0040)
        PC_Debug(0x0D0A, (UInt16*) "\t\t\tR EIR<6>       One or more RX packets have been saved"); // and are ready for software processing ");
    if (eir & 0x0008)
        PC_Debug(0x0D0A, (UInt16*) "\t\t\tR EIR<3>       Packet transmission has completed."); // TXRTS (ECON1<1>) has been cleared by hardware ");
    if (eir & 0x0004)
        PC_Debug(0x0D0A, (UInt16*) "\t\t\tR EIR<2>       Packet transmission has been aborted due to an error."); // Read the ETXSTAT register to determine the cause. TXRTS (ECON1<1>) has been cleared by hardware. ");
    if (eir & 0x0002)
        PC_Debug(0x0D0A, (UInt16*) "\t\t\tR EIR<1>       An RX packet was dropped "); //because there is insufficient space in the RX buffer to store the complete packet or the PKTCNT field is saturated at FFh ");

    //        ENC424DriverResetInterrupt();

    PC_Debug(0x0D0A, (UInt16*) "\r\n");
#endif

    *RetVal = eir;
    return 0;
}

SChar8 ENC424ReadESTAT(UInt16* RetVal) {
    UChar8 retL = 0, retH = 0;
    //    PC_Debug(0x0D0A, (UInt16*) "\t\t\t\t\tCheck2...........");

    ENC424DriverReadCtrlRegBanked8Bit(0x02, UbSFR_ESTATL, &retL);
    //    PC_Debug(0x0D0A, (UInt16*) "\t\t\t\t\tCheck3...........");
    ENC424DriverReadCtrlRegBanked8Bit(0x02, UbSFR_ESTATH, &retH);
    //    PC_Debug(0x0D0A, (UInt16*) "\t\t\t\t\tCheck4...........");
    UInt16 estat = (UInt16) retH << 8 | retL;

#ifdef ENC_DEBUG
    PC_Debug(estat, (UInt16*) "Read ESTAT ");


    if (estat & 0x8000)//== 0x8000
        PC_Debug(0x0D0A, (UInt16*) "\t\t\tR ESTAT<15>      INT,One of the EIR bits is set"); // and enabled by the EIE register");
    else
        PC_Debug(0x0D0A, (UInt16*) "\t\t\tR ESTAT<15>      INT,No enabled interrupts are currently pending");

    if (estat & 0x4000)//== 0x4000
        PC_Debug(0x0D0A, (UInt16*) "\t\t\tR ESTAT<14>      FCIDLE:,Idle"); //Internal flow control state machine is Idle");
    else
        PC_Debug(0x0D0A, (UInt16*) "\t\t\tR ESTAT<14>      FCIDLE:,Busy"); //Internal flow control state machine is busy,Do not modify (ECON1<7:6>) or (MACON2<0>) bits.");

    if (estat & 0x2000)//== 0x2000
        PC_Debug(0x0D0A, (UInt16*) "\t\t\tR ESTAT<13>      RXBUSY:,Receive logic is currently receiving a packet");
    else
        PC_Debug(0x0D0A, (UInt16*) "\t\t\tR ESTAT<13>      RXBUSY:,Receive logic is Idle");

    if (estat & 0x1000)//== 0x1000
        PC_Debug(0x0D0A, (UInt16*) "\t\t\tR ESTAT<12>      CLKRDY:,Normal operation");
    else
        PC_Debug(0x0D0A, (UInt16*) "\t\t\tR ESTAT<12>      CLKRDY:,Internal Ethernet clocks are not running and stable yet");

    if (estat & 0x0400)//== 0x0400
        PC_Debug(0x0D0A, (UInt16*) "\t\t\tR ESTAT<10>      PHYDPX:,PHY Fullduplex"); //is operating in Full-Duplex mode");
    else
        PC_Debug(0x0D0A, (UInt16*) "\t\t\tR ESTAT<10>      PHYDPX:,PHY Halfduplex"); //is operating in Half-Duplex mode");
    if (estat & 0x0100)//== 0x0100
        PC_Debug(0x0D0A, (UInt16*) "\t\t\tR ESTAT<8>       PHYLNK, Link Established"); //Ethernet link has been established");



    PC_Debug(estat & 0x00FF, (UInt16*) "\t\t\tR ESTAT<7:0>     Received PKTCNT Count "); //Number of complete packets that are saved in the RX buffer and ready for software processing. Set the PKTDEC (ECON1<8>) bit to decrement this field.");

    PC_Debug(0x0D0A, (UInt16*) "\r\n");
#endif

    if(!(estat & 0x0100))
        PC_Debug(0x0D0A, (UInt16*) "\t\t\tR ESTAT<8>       PHYLNK, No Ethernet link present");

    *RetVal = estat;

    return 0;
}

SChar8 ENC424ReadMACAddress(UInt64* MACAddress) {
    //TODO: Read MAADR registers
    UInt16 macAddr1 = 0, macAddr2 = 0, macAddr3 = 0;

    //    macAddr1 = retL = retH = 0;
    //    ENC424DriverReadCtrlRegBanked8Bit(0x03, UbSFR_MAADR1L, &retL);
    //    ENC424DriverReadCtrlRegBanked8Bit(0x03, UbSFR_MAADR1H, &retH);
    //    macAddr1 = (UInt16) retH << 8 | retL;
    //    PC_Debug(macAddr1, (UInt16*) "Read UbSFR_MAADR1 ");
    //
    //    macAddr2 = retL = retH = 0;
    //    ENC424DriverReadCtrlRegBanked8Bit(0x03, UbSFR_MAADR2L, &retL);
    //    ENC424DriverReadCtrlRegBanked8Bit(0x03, UbSFR_MAADR2H, &retH);
    //    macAddr2 = (UInt16) retH << 8 | retL;
    //    PC_Debug(macAddr2, (UInt16*) "Read UbSFR_MAADR2 ");
    //
    //    macAddr3 = retL = retH = 0;
    //    ENC424DriverReadCtrlRegBanked8Bit(0x03, UbSFR_MAADR3L, &retL);
    //    ENC424DriverReadCtrlRegBanked8Bit(0x03, UbSFR_MAADR3H, &retH);
    //    macAddr3 = (UInt16) retH << 8 | retL;
    //    PC_Debug(macAddr3, (UInt16*) "Read UbSFR_MAADR3 ");
    ENC424DriverReadCtrlRegBanked16Bit(0x03, UbSFR_MAADR1L, &macAddr1);

#ifdef ENC_DEBUG
    PC_Debug(macAddr1, (UInt16*) "Read UbSFR_MAADR1 ");
#endif

    ENC424DriverReadCtrlRegBanked16Bit(0x03, UbSFR_MAADR2L, &macAddr2);

#ifdef ENC_DEBUG
    PC_Debug(macAddr2, (UInt16*) "Read UbSFR_MAADR2 ");
#endif 

    ENC424DriverReadCtrlRegBanked16Bit(0x03, UbSFR_MAADR3L, &macAddr3);

#ifdef ENC_DEBUG
    PC_Debug(macAddr3, (UInt16*) "Read UbSFR_MAADR3 ");
#endif

    /*
        OUI Organizationally Unique Identifier: The upper three octets of a MAC address are referred to
        as the OUI, and typically are assigned to an organization or company. Microchips OUI is 00-04-A3h.
     *
     *
     OUI Hardware ID
        Octet #1 Octet #2 Octet #3 Octet #4 Octet #5 Octet #6

        Octet#1 LSb
            0: Unicast Address
            1: Multicast/Broadcast Address

        Second bit(1)
            0: Manufacturer Assigned Address
            1: Locally Assigned Address

        Example: A Microchip owned MAC Address.
                    OUI                 Hardware ID
        --------------------------++-------------------------
        Octet #1 Octet #2 Octet #3   Octet #4 Octet #5 Octet #6
          00        04       A3       00      00        01
     */
    *MACAddress = ((UInt64) macAddr3) << 32 | ((UInt64) macAddr2) << 16 | (UInt64) macAddr1;

    return 0;
}

//PHSTAT1,PHCON1,PHSTAT2,PHSTAT3,PHANA,PHANLPA,PHANE,


//Read MAC Address, MAADR1,2,3

//Read MIREGADR

/*
//TODO: may also begin to transmit packets as described in Section 9.1 “Transmitting Packets”.


 */

SChar8 ENC424WritePHY_REG() {

    return 0;
}

SChar8 ENC424ReadPHY_REG() {
    UInt16 PHCON1 = 0,
            PHSTAT1 = 0,
            PHANA = 0,
            PHANLPA = 0,
            PHANE = 0,
            //PHCON2 = 0,
            PHSTAT2 = 0,
            PHSTAT3 = 0;

    ENC424DriverReadPHY_REG(PHY_PHCON1, &PHCON1);
#ifdef ENC_DEBUG
    PC_Debug(PHCON1, (UInt16*) "=======>> PHCON1 Status  ");
#endif

    //    ENC424DriverReadPHY_REG(PHY_PHCON2, &PHCON2);
    //    PC_Debug(PHCON2, (UInt16*) "=======>> PHCON2 Status  ");

    ENC424DriverReadPHY_REG(PHY_PHANA, &PHANA);
#ifdef ENC_DEBUG
    PC_Debug(PHANA, (UInt16*) "=======>> PHANA Status  ");
#endif

    ENC424DriverReadPHY_REG(PHY_PHANLPA, &PHANLPA);
#ifdef ENC_DEBUG
    PC_Debug(PHANLPA, (UInt16*) "=======>> PHANLPA Status  ");
#endif

    ENC424DriverReadPHY_REG(PHY_PHANE, &PHANE);
#ifdef ENC_DEBUG
    PC_Debug(PHANE, (UInt16*) "=======>> PHANE Status  ");
#endif

    ENC424DriverReadPHY_REG(PHY_PHSTAT1, &PHSTAT1);
#ifdef ENC_DEBUG
    PC_Debug(PHSTAT1, (UInt16*) "=======>> PHSTAT1 Status  ");
#endif

    ENC424DriverReadPHY_REG(PHY_PHSTAT2, &PHSTAT2);
#ifdef ENC_DEBUG
    PC_Debug(PHSTAT2, (UInt16*) "=======>> PHSTAT2 Status  ");
#endif

    ENC424DriverReadPHY_REG(PHY_PHSTAT3, &PHSTAT3);
#ifdef ENC_DEBUG
    PC_Debug(PHSTAT3, (UInt16*) "=======>> PHSTAT3 Status  ");
#endif

    //    #define PHY_DEBUG
#ifdef PHY_DEBUG
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /*
            When auto-negotiation is enabled,
            SPD100 (PHCON1<13>) and PFULDPX
            (PHCON1<8>) are control only bits. They
            have no effect on Speed or Duplex modes
            and do not indicate the current selection
            when read.
     */
    /*
    PC_Debug(PHCON1, (UInt16*) "=======>> PHCON1 Status  ");
    if (PHCON1 & 0x8000)
        PC_Debug(0x0D0A, (UInt16*) "R PHCON1<15>      Perform PHY Reset. Hardware automatically clears this bit to ‘0’ when the Reset is complete.");
    else
        PC_Debug(0x0D0A, (UInt16*) "R PHCON1<15>      PHY not in Reset (normal operation)");

    if (PHCON1 & 0x4000)
        PC_Debug(0x0D0A, (UInt16*) "R PHCON1<14>      Loopback enabled.");
    else
        PC_Debug(0x0D0A, (UInt16*) "R PHCON1<14>      Normal operation");

    if (PHCON1 & 0x2000)
        PC_Debug(0x0D0A, (UInt16*) "R PHCON1<13>      100 Mbps");
    else
        PC_Debug(0x0D0A, (UInt16*) "R PHCON1<13>      10 Mbps");

    if (PHCON1 & 0x1000)
        PC_Debug(0x0D0A, (UInt16*) "R PHCON1<12>      Auto-negotiation enabled. SPD100 and PFULDPX are ignored.");
    else
        PC_Debug(0x0D0A, (UInt16*) "R PHCON1<12>      Auto-negotiation disabled. SPD100 and PFULDPX control the operating speed and duplex.");

    if (PHCON1 & 0x0800)
        PC_Debug(0x0D0A, (UInt16*) "R PHCON1<11>      PHY powered down");
    else
        PC_Debug(0x0D0A, (UInt16*) "R PHCON1<11>      PHY Normal operation");

    if (PHCON1 & 0x0200)
        PC_Debug(0x0D0A, (UInt16*) "R PHCON1<9>       Restart the auto-negotiation process. Hardware automatically clears this bit to ‘0’ when the auto-negotiation process starts.");
    else
        PC_Debug(0x0D0A, (UInt16*) "R PHCON1<9>       Normal operation");

    if (PHCON1 & 0x0100)
        PC_Debug(0x0D0A, (UInt16*) "R PHCON1<8>       Full duplex");
    else
        PC_Debug(0x0D0A, (UInt16*) "R PHCON1<8>       Half duplex");

    PC_Debug(0x0D0A, (UInt16*) "\r\n");
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////
    PC_Debug(PHCON2, (UInt16*) "=======>> PHCON2 Status  ");

    if (PHCON2 & 0x2000)
        PC_Debug(0x0D0A, (UInt16*) "R PHCON2<13>     Energy detect power-down enabled. PHY automatically powers up and down based on the state of EDSTAT.");
    else
        PC_Debug(0x0D0A, (UInt16*) "R PHCON2<13>     Energy detect power-down disabled. Use this setting for maximal compatibility.");

    if (PHCON2 & 0x0800)
        PC_Debug(0x0D0A, (UInt16*) "R PHCON2<11>     Less energy is required to wake the PHY from energy detect power-down  ");
    else
        PC_Debug(0x0D0A, (UInt16*) "R PHCON2<11>     Normal energy detect threshold");

    if (PHCON2 & 0x0004)
        PC_Debug(0x0D0A, (UInt16*) "R PHCON2<2>      Force immediate link up, even when no link partner is present (100 Mbps operation only)");
    else
        PC_Debug(0x0D0A, (UInt16*) "R PHCON2<2>      Normal operation");

    if (PHCON2 & 0x0002)
        PC_Debug(0x0D0A, (UInt16*) "R PHCON2<1>      Energy detect circuit has detected energy on the TPIN+/- pins within the last 256 ms");
    else
        PC_Debug(0x0D0A, (UInt16*) "R PHCON2<1>      No energy has been detected on the TPIN+/- pins within the last 256 ms");

    PC_Debug(0x0D0A, (UInt16*) "\r\n");

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////
    PC_Debug(PHANE, (UInt16*) "=======>> PHANE Status  ");

    if (PHANE & 0x0010)
        PC_Debug(0x0D0A, (UInt16*) "R PHANE<4>       Parallel detection did not detect a valid link partner; automatically cleared when register is read");
    else
        PC_Debug(0x0D0A, (UInt16*) "R PHANE<4>       Parallel detection is still in progress or a valid link partner is connected");

    if (PHANE & 0x0002)
        PC_Debug(0x0D0A, (UInt16*) "R PHANE<1>       PHANLPA register has been written with a new value from the link partner; automatically cleared when register is read");
    else
        PC_Debug(0x0D0A, (UInt16*) "R PHANE<1>       PHANLPA contents have not changed since the last read of PHANE");

    if (PHANE & 0x0001)
        PC_Debug(0x0D0A, (UInt16*) "R PHANE<0>       Link partner implements auto-negotiation");
    else
        PC_Debug(0x0D0A, (UInt16*) "R PHANE<0>       Link partner does not implement auto-negotiation");

    PC_Debug(0x0D0A, (UInt16*) "\r\n");

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////
    PC_Debug(PHANLPA, (UInt16*) "=======>> PHANLPA Status  ");

    if (PHANLPA & 0x8000)
        PC_Debug(0x0D0A, (UInt16*) "R PHANLPA<15>    Link partner PHY supports auto-negotiation next page abilities");
    else
        PC_Debug(0x0D0A, (UInt16*) "R PHANLPA<15>    Link partner PHY does not support auto-negotiation next page abilitie");

    if (PHANLPA & 0x4000)
        PC_Debug(0x0D0A, (UInt16*) "R PHANLPA<14>    Link partner PHY has successfully received the local PHY abilities saved in PHANA");
    else
        PC_Debug(0x0D0A, (UInt16*) "R PHANLPA<14>    Link partner PHY has not received the local PHY abilities saved in PHANA");

    if (PHANLPA & 0x2000)
        PC_Debug(0x0D0A, (UInt16*) "R PHANLPA<13>    Link partner PHY has a Fault condition present");
    else
        PC_Debug(0x0D0A, (UInt16*) "R PHANLPA<13>    Link partner PHY does not have a Fault condition present");


    if (PHANLPA & 0x0C00)
        PC_Debug(0x0D0A, (UInt16*) "R PHANLPA<11:10> Link partner supports both symmetric PAUSE and asymmetric PAUSE toward local device");
    else if (PHANLPA & 0x0800)
        PC_Debug(0x0D0A, (UInt16*) "R PHANLPA<11:10> Link partner supports asymmetric PAUSE toward local device only; it can transmit PAUSE control frames, but cannot act upon PAUSE frames sent to it");
    else if (PHANLPA & 0x0400)
        PC_Debug(0x0D0A, (UInt16*) "R PHANLPA<11:10> Link partner supports symmetric PAUSE only, and generates and responds to PAUSE control frames");
    else if ((PHANLPA & 0x0C00) == 0x00)
        PC_Debug(0x0D0A, (UInt16*) "R PHANLPA<11:10> Link partner does not support PAUSE flow control");


    if (PHANLPA & 0x0200)
        PC_Debug(0x0D0A, (UInt16*) "R PHANLPA<9>     Link partner PHY is capable of operating in 100Base-T4 mode");
    else
        PC_Debug(0x0D0A, (UInt16*) "R PHANLPA<9>     Link partner PHY is incapable of operating in 100Base-T4 mode");

    if (PHANLPA & 0x0100)
        PC_Debug(0x0D0A, (UInt16*) "R PHANLPA<8>     Link partner PHY is capable of 100Base-TX full-duplex operation");
    else
        PC_Debug(0x0D0A, (UInt16*) "R PHANLPA<8>     Link partner PHY is incapable of 100Base-TX full-duplex operation");

    if (PHANLPA & 0x0080)
        PC_Debug(0x0D0A, (UInt16*) "R PHANLPA<7>     Link partner PHY is capable of 100Base-TX half-duplex operation");
    else
        PC_Debug(0x0D0A, (UInt16*) "R PHANLPA<7>     Link partner PHY is incapable of 100Base-TX half-duplex operation");

    if (PHANLPA & 0x0040)
        PC_Debug(0x0D0A, (UInt16*) "R PHANLPA<6>     Link partner PHY is capable of 10Base-T full-duplex operation");
    else
        PC_Debug(0x0D0A, (UInt16*) "R PHANLPA<6>     Link partner PHY is incapable of 10Base-T full-duplex operation");

    if (PHANLPA & 0x0020)
        PC_Debug(0x0D0A, (UInt16*) "R PHANLPA<5>     Link partner PHY is capable of 10Base-T half-duplex operation");
    else
        PC_Debug(0x0D0A, (UInt16*) "R PHANLPA<5>     Link partner PHY is incapable of 10Base-T half-duplex operation");

    if (PHANLPA & 0x0001)
        PC_Debug(0x0D0A, (UInt16*) "R PHANLPA<4:0>   IEEE 802.3 Std.");
    PC_Debug(0x0D0A, (UInt16*) "\r\n");


    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////
    PC_Debug(PHANA, (UInt16*) "=======>> PHANA Status  ");

    if (PHANA & 0x8000)
        PC_Debug(0x0D0A, (UInt16*) "R PHANA<15>      Invalid");
    else
        PC_Debug(0x0D0A, (UInt16*) "R PHANA<15>      Local PHY does not support auto-negotiation next page abilities");

    if (PHANA & 0x2000)
        PC_Debug(0x0D0A, (UInt16*) "R PHANA<13>      Local PHY has a Fault condition present");
    else
        PC_Debug(0x0D0A, (UInt16*) "R PHANA<13>      Local PHY does not have a Fault condition present");


    if (PHANA & 0x0C00)
        PC_Debug(0x0D0A, (UInt16*) "R PHANA<11:10>   Local device supports both symmetric PAUSE and asymmetric PAUSE toward local device");
    else if (PHANA & 0x0800)
        PC_Debug(0x0D0A, (UInt16*) "R PHANA<11:10>   Local device supports asymmetric PAUSE toward link partner only");
    else if (PHANA & 0x0400)
        PC_Debug(0x0D0A, (UInt16*) "R PHANA<11:10>   Local device supports symmetric PAUSE only (Normal Flow Control mode)");
    else if ((PHANA & 0x0C00) == 0x00)
        PC_Debug(0x0D0A, (UInt16*) "R PHANA<11:10>   Local device does not support PAUSE flow control");


    if (PHANA & 0x0100)
        PC_Debug(0x0D0A, (UInt16*) "R PHANA<8>       Local PHY is capable of 100Base-TX full-duplex operation");
    else
        PC_Debug(0x0D0A, (UInt16*) "R PHANA<8>       Local PHY is incapable of 100Base-TX full-duplex operation");

    if (PHANA & 0x0080)
        PC_Debug(0x0D0A, (UInt16*) "R PHANA<7>       Local PHY is capable of 100Base-TX half-duplex operation");
    else
        PC_Debug(0x0D0A, (UInt16*) "R PHANA<7>       Local PHY is incapable of 100Base-TX half-duplex operation");

    if (PHANA & 0x0040)
        PC_Debug(0x0D0A, (UInt16*) "R PHANA<6>       Local PHY is capable of 10Base-T full-duplex operation");
    else
        PC_Debug(0x0D0A, (UInt16*) "R PHANA<6>       Local PHY is incapable of 10Base-T full-duplex operation");

    if (PHANA & 0x0020)
        PC_Debug(0x0D0A, (UInt16*) "R PHANA<5>       Local PHY is capable of 10Base-T half-duplex operation");
    else
        PC_Debug(0x0D0A, (UInt16*) "R PHANA<5>       Local PHY is incapable of 10Base-T half-duplex operation");

    if (PHANA & 0x0001)
        PC_Debug(0x0D0A, (UInt16*) "R PHANA<4:0>     IEEE 802.3 Std.");

    PC_Debug(0x0D0A, (UInt16*) "\r\n");

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////
    PC_Debug(PHSTAT1, (UInt16*) "=======>> PHSTAT1 Status  ");
    if (PHSTAT1 & 0x4000)
        PC_Debug(0x0D0A, (UInt16*) "R PHSTAT1<14>     PHY is capable of 100Base-TX full-duplex operation");
    else
        PC_Debug(0x0D0A, (UInt16*) "R PHSTAT1<14>     Invalid condition");

    if (PHSTAT1 & 0x2000)
        PC_Debug(0x0D0A, (UInt16*) "R PHSTAT1<13>     PHY is capable of 100Base-TX half-duplex operation");
    else
        PC_Debug(0x0D0A, (UInt16*) "R PHSTAT1<13>     Invalid condition");

    if (PHSTAT1 & 0x1000)
        PC_Debug(0x0D0A, (UInt16*) "R PHSTAT1<12>     PHY is capable of 10Base-T full-duplex operation");
    else
        PC_Debug(0x0D0A, (UInt16*) "R PHSTAT1<12>     Invalid condition");

    if (PHSTAT1 & 0x0800)
        PC_Debug(0x0D0A, (UInt16*) "R PHSTAT1<11>     PHY is capable of 10Base-T half-duplex operation");
    else
        PC_Debug(0x0D0A, (UInt16*) "R PHSTAT1<11>     Invalid condition");

    if (PHSTAT1 & 0x0020)
        PC_Debug(0x0D0A, (UInt16*) "R PHSTAT1<5>     Auto-negotiation is complete");
    else
        PC_Debug(0x0D0A, (UInt16*) "R PHSTAT1<5>     Auto-negotiation is disabled or still in progress");

    if (PHSTAT1 & 0x0010)
        PC_Debug(0x0D0A, (UInt16*) "R PHSTAT1<4>     Remote Fault condition has been detected. This bit latches high and automatically returns to ‘0’ after PHSTAT1 is read.");
    else
        PC_Debug(0x0D0A, (UInt16*) "R PHSTAT1<4>     No remote Fault has been detected since the last read of PHSTAT1");

    if (PHSTAT1 & 0x0008)
        PC_Debug(0x0D0A, (UInt16*) "R PHSTAT1<3>     PHY is capable of auto-negotiation");
    else
        PC_Debug(0x0D0A, (UInt16*) "R PHSTAT1<3>     Invalid condition");

    if (PHSTAT1 & 0x0004)
        PC_Debug(0x0D0A, (UInt16*) "R PHSTAT1<2>     Ethernet link is established and has stayed continuously established since the last read of PHSTAT1");
    else
        PC_Debug(0x0D0A, (UInt16*) "R PHSTAT1<2>     Ethernet link is not established or was not established for a period since the last read of PHSTAT1");

    if (PHSTAT1 & 0x0001)
        PC_Debug(0x0D0A, (UInt16*) "R PHSTAT1<0>     PHY has extended capability registers at addresses, 16 thru 31");
    else
        PC_Debug(0x0D0A, (UInt16*) "R PHSTAT1<0>     Invalid condition");

    PC_Debug(0x0D0A, (UInt16*) "\r\n");


    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////
    PC_Debug(PHSTAT2, (UInt16*) "=======>> PHSTAT2 Status  ");

    if (PHSTAT2 & 0x0010)
        PC_Debug(0x0D0A, (UInt16*) "R PHSTAT2<4>     Wiring on TPIN+/- pins is reversed polarity. PHY internally swaps the TPIN+/- signals to get the correct polarity.");
    else
        PC_Debug(0x0D0A, (UInt16*) "R PHSTAT2<4>     Wiring on TPIN+/- is correct polarity");

    PC_Debug(0x0D0A, (UInt16*) "\r\n");
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////
    PC_Debug(PHSTAT3, (UInt16*) "=======>> PHSTAT3 Status  ");

    if (PHSTAT3 & 0x0018)
        PC_Debug(0x0D0A, (UInt16*) "R PHSTAT3<4:2>   100 Mbps, full duplex");
    else if (PHSTAT3 & 0x0014)
        PC_Debug(0x0D0A, (UInt16*) "R PHSTAT3<4:2>   10 Mbps, full duplex");
    else if (PHSTAT3 & 0x0008)
        PC_Debug(0x0D0A, (UInt16*) "R PHSTAT3<4:2>   100 Mbps, half duplex");
    else if (PHSTAT3 & 0x0004)
        PC_Debug(0x0D0A, (UInt16*) "R PHSTAT3<4:2>   10 Mbps, half duplex");

    PC_Debug(0x0D0A, (UInt16*) "\r\n");
     */

#endif
    return 0;
}
