
#include "ENC424J600Driver.h"

/**
 * Should Define in c file, not in header file and redefine as extern in other files\n
 * This variable will be use in Interrupt Functions too. so defined as volatile.
 */
volatile UChar8 DataAvailable = 0;

/**
 * Should Define in c file, not in header file and redefine as extern in other files
 */

UChar8 CurrentBankSelected = 0;
//u16 delay100u = 100;
//u16 delay5us = 5;


UChar8 retL = 0;
UChar8 retH = 0;
UChar8 repeat = 0;
UInt16 retVal = 0;

SChar8 ENC424DriverStartup() {
    //write-verify-reset-reverify

    //    __delay_ms(2000);
    //    s8 retfunc = 0;

#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "W Selecting Bank 2");
#endif
    repeat = 0;
    ENC424DriverWriteBankSelect(0x0002);
    while (repeat++ < 10 && retH != 0x0002) {
        ENC424DriverReadBankSelect(&retH);
    }
#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "W Bank 2 is selected ");
#endif

    while (retVal != 0x1234 && repeat++ < 10) {
#ifdef ENC_DEBUG
        PC_Debug(0x0D0A, (UInt16*) "W Checking If EUDAST SFR is accessible...");
#endif
        //1. Write 1234h to EUDAST.
#ifdef ENC_DEBUG
        PC_Debug(0x0D0A, (UInt16*) "W Setting EUDAST by 0x1234");
#endif
        ENC424DriverWriteCtrlRegBanked8Bit(0x03, UbSFR_EUDASTL, 0x34);
        ENC424DriverWriteCtrlRegBanked8Bit(0x03, UbSFR_EUDASTH, 0x12);

        /*
           2. Read EUDAST to see if it now equals 1234h. If
           it does not, the SPI/PSP interface may not be
           ready yet, so return to step 1 and try again.
         */
        //ENC424ReadEUDAST(&ret);
        retL = retH = 0;
        ENC424DriverReadCtrlRegBanked8Bit(0x03, UbSFR_EUDASTL, &retL);
        ENC424DriverReadCtrlRegBanked8Bit(0x03, UbSFR_EUDASTH, &retH);

        retVal = (UInt16) retH << 8 | retL;
        //        PC_Debug(retL, (u16*) "Read EUDASTL");
        //        PC_Debug(retH, (u16*) "Read EUDASTH");
        //        PC_Debug(0x00, (u16*) "\r\n");
#ifdef ENC_DEBUG
        PC_Debug(retVal, (UInt16*) "R EUDAST Polling");
        PC_Debug(0x0D0A, (UInt16*) "\r\n");
#endif

        __delay_ms(1000);
        //Tested OK
    }

    if (repeat > 10) return -1;
    repeat = 0;
#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "W Checking SFR is OK");

    PC_Debug(0x0D0A, (UInt16*) "W Checking If CLKRDY (ESTAT<12>) is set...");
#endif
    //3. Poll CLKRDY (ESTAT<12>) and wait for it to become set.
    do {
        retVal = 0;
        //ENC424ReadESTAT(&ret);
        retL = retH = 0;
        ENC424DriverReadCtrlRegBanked8Bit(0x03, UbSFR_ESTATL, &retL);
        ENC424DriverReadCtrlRegBanked8Bit(0x03, UbSFR_ESTATH, &retH);

        retVal = (UInt16) retH << 8 | retL;
#ifdef ENC_DEBUG
        PC_Debug(retVal, (UInt16*) "R ESTAT Polling");
        PC_Debug(0x0D0A, (UInt16*) "\r\n");
#endif

        __delay_ms(500);
        //Tested OK
    } while ((retVal & 0x1000) != 0x1000 && repeat++ < 10);
#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "W Checking CLKRDY is OK");
#endif

    if (repeat > 10) return -1;
    repeat = 0;

#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "W Sending SystemReset signal...");
#endif
    //4. Issue a System Reset command by setting ETHRST (ECON2<4>).
    ENC424DriverSystemReset();
    /*
       5. In software, wait at least 25 μs for the Reset to
       take place and the SPI/PSP interface to begin
       operating again.
     */
    __delay_us(d25us);
    __delay_us(d25us);
#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "W SystemReset is success");
#endif

    /*
       6. Read EUDAST to confirm that the System Reset
       took place. EUDAST should have reverted back
       to its Reset default of 0000h.
     */
#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "W Checking If EUDAST SFR is zero after reset...");
#endif
    retVal = retL = retH = 0;
    ENC424DriverReadCtrlRegBanked8Bit(0x03, UbSFR_EUDASTL, &retL);
    ENC424DriverReadCtrlRegBanked8Bit(0x03, UbSFR_EUDASTH, &retH);

    retVal = (UInt16) retH << 8 | retL;

#ifdef ENC_DEBUG
    PC_Debug(retVal, (UInt16*) "Read EUDAST ");
    PC_Debug(0x0D0A, (UInt16*) "\r\n");
#endif

    //test it
    if (retVal != 0) return -1;
#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "W Checking EUDAST SFR is OK");
#endif
    /*
        7. Wait at least 256 μs for the PHY registers and
        PHY status bits to become available.
        The ENCX24J600 is now ready to accept further
        commands.
     */
    __delay_us(256);
#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "  Ethernet Startup is Successfully completed.");
#endif
    return 0;
}

SChar8 ENC424DriverInit() {

    ENC424DriverDisableRX();
    ENC424DriverResetInterrupt();

#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "W Setting RXFWM to 12KByte , RXEWM to 10KB");
#endif
    ENC424DriverWriteCtrlRegBanked8Bit(0x03, UbSFR_ERXWML, 0x6A);
    ENC424DriverWriteCtrlRegBanked8Bit(0x03, UbSFR_ERXWMH, 0x80);

#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "W Device enabled (normal operation)");
    PC_Debug(0x0D0A, (UInt16*) "W No automatic source address insertion");
    PC_Debug(0x0D0A, (UInt16*) "W Disable CLKOUT,No output (DC sinking to VSS)");
    PC_Debug(0x0D0A, (UInt16*) "W Automatic flow control enabled");
#endif
    //disable CLKOUT output

    ENC424DriverWriteCtrlRegBanked8Bit(0x03, UbSFR_ECON2H, 0xC0);
    ENC424DriverWriteCtrlRegBanked8Bit(0x03, UbSFR_ECON2L, 0x80);


    /*
    8.4 Transmit Buffer
    No specific transmit buffer is defined. The host applications
    may write frames to be transmitted to any unused
    space in the SRAM buffer; no initialization is necessary.
     */


    //Mac Init
    //Setting MACON2 should be read/write with UnBanked function
    //    ENC424DriverWriteCtrlRegUnbanked16Bit(UbSFR_MACON2H, 0x40B6);
#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "W Setting MACON2");
#endif
    ENC424DriverWriteCtrlRegBanked16Bit(0x02, UbSFR_MACON2L, 0x4036);


    retVal = retL = retH = 0;
    repeat = 0;
    while ((retVal & 0x10) != 0x10 && repeat++ < 10) {
        retL = retH = 0;
        ENC424DriverReadCtrlRegBanked8Bit(0x02, UbSFR_MACON2L, &retL);
        ENC424DriverReadCtrlRegBanked8Bit(0x02, UbSFR_MACON2H, &retH);

        retVal = (UInt16) retH << 8 | retL;
#ifdef ENC_DEBUG
        PC_Debug(retVal, (UInt16*) "Read MACON2 ");
        PC_Debug(0x0D0A, (UInt16*) "\r\n");
#endif

        if ((retL & 0x10) != 0x10) {
#ifdef ENC_DEBUG
            PC_Debug(0x0D0A, (UInt16*) "W Setting MACON2");
#endif
            ENC424DriverWriteCtrlRegBanked16Bit(0x02, UbSFR_MACON2L, 0x4036);//0x40b6
        }
        __delay_ms(1000);
    }

    if (repeat > 10) return -1;



    //Depending on the application, the PHY may need to be
    //configured during initialization. Typically, when using
    //auto-negotiation, users should write 0x05E1 to PHANA
    //to advertise flow control capability. Only special test
    //code, such as when attempting to do loopback tests,
    //needs other settings in the PHY to be reconfigured



    //Check If link is established
    while ((retVal & 0x0100) != 0x0100) {
#ifdef ENC_DEBUG
        PC_Debug(0x0D0A, (UInt16*) "W Checking If PHY link is established...");
#endif
        ENC424ReadESTAT(&retVal);
        __delay_ms(500);
    }

#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "W Checking PHY link is OK ...");

    PC_Debug(0x0D0A, (UInt16*) "W Checking If any INTerrupt is pendding...");
#endif

    ENC424ReadESTAT(&retVal);
    if (retVal & 0x8000) {
#ifdef ENC_DEBUG
        PC_Debug(0x0D0A, (UInt16*) "W Some INTerrupt pendding...");
        PC_Debug(0x0D0A, (UInt16*) "W Reset INT...");
#endif
        ENC424DriverResetInterrupt();
    }

    /*
        Before transmitting the first packet after link establishment
        or auto-negotiation, the MAC duplex configuration
        must be manually set to match the duplex configuration
        of the PHY. To do this, configure FULDPX
        (MACON2<0>) to match PHYDPX (ESTAT<10>).

     * Read ESTAT 10th bit(ESTAT<10>), set it to  MACON2<0>
     *
     * ,config MABBIPG, default value is correct.
     **/


    retL = retH = 0;
    ENC424DriverReadCtrlRegBanked8Bit(0x02, UbSFR_ESTATL, &retL);
    ENC424DriverReadCtrlRegBanked8Bit(0x02, UbSFR_ESTATH, &retH);
    UInt16 estat = (UInt16) retH << 8 | retL;
#ifdef ENC_DEBUG
    PC_Debug(estat, (UInt16*) "Read ESTAT ");
    PC_Debug(0x0D0A, (UInt16*) "\r\n");
#endif

    if ((estat & 0x0400)) {
#ifdef ENC_DEBUG
        PC_Debug(0x0D0A, (UInt16*) "  \t\tFullDuplex config is detected...");
#endif

        //        AUTOFC is set by AUTOFC bit (ECON2<7>)
        //        Never change this on the AUTOFC
        //        PC_Debug(0x0D0A, (UInt16*) "W Configuring ECON1<7:6> (FCOP<1:0>) to enable FC periodically send pause frames ");
        //        ENC424DriverBitSetBanked(0x02, UbSFR_ECON1L, 0x0080); //FCOP<1:0> = 10 to enable FC periodically send pause frames

        retL = retH = 0;
        ENC424DriverReadCtrlRegBanked8Bit(0x02, UbSFR_MACON2L, &retL);
        ENC424DriverReadCtrlRegBanked8Bit(0x02, UbSFR_MACON2H, &retH);
        UInt16 macon2 = (UInt16) retH << 8 | retL;
#ifdef ENC_DEBUG
        PC_Debug(macon2, (UInt16*) "Read MACON2 ");

        PC_Debug(0x0D0A, (UInt16*) "W Configuring MACON2 to match FullDuplex config of the PHY...");
#endif
        //TODO: if(retVal&0x0400) == 0x0400) configure for fullduplex
        ENC424DriverWriteCtrlRegBanked16Bit(0x02, UbSFR_MACON2L, macon2 | ((estat & 0x0400) >> 10)); //macon2=0x40B6
#ifdef ENC_DEBUG
        PC_Debug(0x0D0A, (UInt16*) "\r\n");
#endif
    }
    //
    //        retVal = retL = retH = 0;
    //        ENC424DriverReadCtrlRegBanked8Bit(0x02, UbSFR_MACON2L, &retL);
    //        ENC424DriverReadCtrlRegBanked8Bit(0x02, UbSFR_MACON2H, &retH);
    //
    //        retVal = (UInt16) retH << 8 | retL;
    //        PC_Debug(retVal, (UInt16*) "Read MACON2 ");
    //        PC_Debug(0x0D0A, (UInt16*) "\r\n");


#ifdef ENC_DEBUG
    //    PC_Debug(0x0D0A, (UInt16*) "W Configuring MACON1 by 0x001F to loopback and pass all frame...");
    PC_Debug(0x0D0A, (UInt16*) "W Configuring MACON1 by 0x000F to pass all frame...");
#endif
    ENC424DriverWriteCtrlRegBanked8Bit(0x02, UbSFR_MACON1L, 0x0F); //0x1x for loop back
    ENC424DriverWriteCtrlRegBanked8Bit(0x02, UbSFR_MACON1H, 0x00);





    //    PC_Debug(0x0D0A, (UInt16*) "W Configuring MACON1 by 0x000D...");
    //    ENC424DriverWriteCtrlRegBanked16Bit(0x02, UbSFR_MACON1L, 0x000D);
#ifdef ENC_DEBUG
    ENC424DriverReadCtrlRegBanked8Bit(0x02, UbSFR_MACON1L, &retL);
    ENC424DriverReadCtrlRegBanked8Bit(0x02, UbSFR_MACON1H, &retH);
    retVal = (UInt16) retH << 8 | retL;
    PC_Debug(retVal, (UInt16*) "Read MACON1 ");
    PC_Debug(0x0D0A, (UInt16*) "\r\n");
#endif


    /*
     Note: When auto-negotiation is enabled,
SPD100 (PHCON1<13>) and PFULDPX
(PHCON1<8>) are control only bits. They
have no effect on Speed or Duplex modes
and do not indicate the current selection
when read.
     */

    //EIDLED

    return 0; //success
}

SChar8 ENC424DriverResetPHY() {
    /*
     PHYCON1
        bit 15 PRST: PHY Reset bit
        1 = Perform PHY Reset. Hardware automatically clears this bit to ‘0’ when the Reset is complete.
        0 = PHY not in Reset (normal operation)
        bit 14 PLOOPBK: PHY Loopback Enable bit
        1 = Loopback enabled
        0 = Normal operation
        bit 13 SPD100: PHY Speed Select Control bit(1)
        1 = 100 Mbps
        0 = 10 Mbps
        bit 12 ANEN: PHY Auto-Negotiation Enable bit
        1 = Auto-negotiation enabled. SPD100 and PFULDPX are ignored.
        0 = Auto-negotiation disabled. SPD100 and PFULDPX control the operating speed and duplex.
        bit 11 PSLEEP: PHY Sleep Enable bit
        1 = PHY powered down
        0 = Normal operation
        bit 10 Reserved: Write as ‘0’, ignore on read
        bit 9 RENEG: Restart Auto-Negotiation Control bit
        1 = Restart the auto-negotiation process. Hardware automatically clears this bit to ‘0’ when the
        auto-negotiation process starts.
        0 = Normal operation
        bit 8 PFULDPX: PHY Duplex Select Control bit(1)
        1 = Full duplex
        0 = Half duplex
        bit 7 Reserved: Write as ‘0’, ignore on read
     */
    UInt16 ret = 0x8000;
#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "Reset ing PHY...");
#endif
    ENC424DriverWritePHY_REG(PHY_PHCON1, ret);
    while (ret & 0x8000) {
        ENC424DriverReadPHY_REG(PHY_PHCON1, &ret);
#ifdef ENC_DEBUG
        PC_Debug(ret, (UInt16*) "Reset ing PHY...");
#endif
    }
#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "Setting PHYCON1...");
#endif
    ENC424DriverWritePHY_REG(PHY_PHCON1, 0x1100);
    return 0;
}

SChar8 ENC424DriverResetInterrupt() {
    //TODO: change write ctrl reg with clear bit field command, if needed

    ENC424DriverDisableInterrupt();
    ENC424DriverEnableInterrupt();
#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "Interrupt is cleared...");
#endif
    return 0;
}

SChar8 ENC424DriverSystemReset() {

    PIC30FSPIWriteOpcode(0xCA);
    __delay_us(25);
    __delay_us(256);
#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "System Reset");
#endif

    return 0;
}

SChar8 ENC424DriverReadBankSelect(UChar8 *Bank) {
    // 0xC800; //RBSEL
    PIC30FSPIReadAByte(0xC8, Bank);
    return 0;
}

SChar8 ENC424DriverWriteBankSelect(UChar8 Bank) {
    UChar8 command = 0;
    switch (Bank) {
        case 0:
            command = 0xC0; //B0SEL
            break;
        case 1:
            command = 0xC2; //B1SEL
            break;
        case 2:
            command = 0xC4; //B2SEL
            break;
        case 3:
            command = 0xC6; //B3SEL
            break;
    }
    PIC30FSPIWriteOpcode(command);
#ifdef ENC_DEBUG
    PC_Debug(Bank, (UInt16*) "Bank Selected ");
#endif
    return 0;
}

SChar8 ENC424DriverBitSetBanked(UChar8 BankNo, UInt16 UbSFR_Reg, UInt16 Value) {
    //Bit Field(s) Set BFS 100a aaaa dddd dddd DDDD DDDD DDDD DDDD

    //Unlike the WCR opcode, BFS and BFC
    //cannot be used to modify MAC or MII
    //registers. Never use these opcodes on
    //MAC and MII registers.
    if ((UbSFR_Reg >= UbSFR_MACON1L && UbSFR_Reg <= UbSFR_MISTATH) || UbSFR_Reg >= UbSFR_EGPDATA) return -1;
    ////////////////////////////////////////////////////////////////////////////////////Test it for ETXST
    if (BankNo > 3) return -1;
#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "Bit Set ");
#endif
    ENC424DriverWriteBankSelect(BankNo);
    PIC30FSPIWriteTwoByte((0x80 | (UbSFR_Reg & 0x9F)), Value);
    return 0;
}

SChar8 ENC424DriverBitClearBanked(UChar8 BankNo, UInt16 UbSFR_Reg, UInt16 Value) {
    //Bit Field(s) Clear BFC 101a aaaa dddd dddd DDDD DDDD

    //Unlike the WCR opcode, BFS and BFC
    //cannot be used to modify MAC or MII
    //registers. Never use these opcodes on
    //MAC and MII registers.
    if ((UbSFR_Reg >= UbSFR_MACON1L && UbSFR_Reg <= UbSFR_MISTATH) || UbSFR_Reg >= UbSFR_EGPDATA) return -1;
    ////////////////////////////////////////////////////////////////////////////////////Test it for ETXST
    if (BankNo > 3) return -1;
#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "Bit Clear ");
#endif
    ENC424DriverWriteBankSelect(BankNo);
    PIC30FSPIWriteTwoByte((0xA0 | (UbSFR_Reg & 0xBF)), Value);

    return 0;
}

SChar8 ENC424DriverPacketCountDecrement() {
    //    SETPKTDEC 1100 1100 Decrements PKTCNT by setting PKTDEC (ECON1<8>)
#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "W Decrements PKTCNT (ECON1<8>)");
#endif
    PIC30FSPIWriteOpcode(0xCC);
    return 0;
}

SChar8 ENC424DriverEnableTX() {
    //    SETTXRTS 1101 0100 Sets TXRTS (ECON1<1>), sends an Ethernet packet
#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "W Enable TX ");
#endif
    PIC30FSPIWriteOpcode(0xD4);
    return 0;
}

SChar8 ENC424DriverConfigurInitRX() {
#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "Disable RX if Activated...\t\tReconfiguring...."); //0x005F
#endif
    ENC424DriverDisableRX();
    /*
      In any mode, frames which cannot fit in the receive
      buffer, or would cause the PKTCNT field (ESTAT<7:0>)
      to overflow, are still discarded.
     */
#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "W Configuring ERXFCON(Receivec Filter) by ..."); //0x005F
#endif
    //clear the RXEN bit prior to changing any receive filter settings.
    ENC424DriverBitClearBanked(0x01, UbSFR_ERXFCONL, ~0x5F);
    ENC424DriverBitClearBanked(0x01, UbSFR_ERXFCONH, ~0x01);

    ENC424DriverBitSetBanked(0x01, UbSFR_ERXFCONL, 0x5F);
    ENC424DriverBitSetBanked(0x01, UbSFR_ERXFCONH, 0x01);

#ifdef ENC_DEBUG
    ENC424DriverReadCtrlRegBanked8Bit(0x01, UbSFR_ERXFCONL, &retL);
    ENC424DriverReadCtrlRegBanked8Bit(0x01, UbSFR_ERXFCONH, &retH);
    retVal = (UInt16) retH << 8 | retL;
    PC_Debug(retVal, (UInt16*) "Read ERXFCON ");
    PC_Debug(0x0D0A, (UInt16*) "\r\n");
#endif

    //        PC_Debug(0x0D0A, (UInt16*) "W Configuring ERXFCON by 0x005E to Promiscuous MODE...");
    //        ENC424DriverBitSetBanked(0x01, UbSFR_ERXFCONL, 0x5E);
    //        ENC424DriverBitSetBanked(0x01, UbSFR_ERXFCONH, 0x00);

    ////////////////////////////////////
#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "W Setting ERXST");
#endif
    //Setting ERXST  14KB for received buffer, word-aligned
    ENC424DriverWriteCtrlRegBanked8Bit(0x00, UbSFR_ERXSTL, ERXST << 8);
    ENC424DriverWriteCtrlRegBanked8Bit(0x00, UbSFR_ERXSTH, ERXST >> 8);

#ifdef ENC_DEBUG
    ENC424DriverReadCtrlRegBanked8Bit(0x00, UbSFR_ERXSTL, &retL);
    ENC424DriverReadCtrlRegBanked8Bit(0x00, UbSFR_ERXSTH, &retH);
    retVal = (UInt16) retH << 8 | retL;
    PC_Debug(retVal, (UInt16*) "Read ERXST ");
    PC_Debug(0x0D0A, (UInt16*) "\r\n");
#endif

#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "R Checking If ERXST is equal to ERXHEAD...");
#endif

    ENC424DriverReadCtrlRegBanked8Bit(0x00, UbSFR_ERXHEADL, & retL);
    ENC424DriverReadCtrlRegBanked8Bit(0x00, UbSFR_ERXHEADH, & retH);
    retVal = (UInt16) (retH << 8) | retL;

#ifdef ENC_DEBUG
    PC_Debug(retVal, (UInt16*) "R ERXHEAD ");
#endif

    if (retVal != ERXST) {
        PC_Debug(0x0A0D, (UInt16*) "R RX not ready");
        return -1; //test it
    }
#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "\t\tW Checking is OK");
    PC_Debug(0x0D0A, (UInt16*) "W Setting ERXTAIL by 0x5FFE");
#endif
    ENC424DriverWriteCtrlRegBanked16Bit(0x00, UbSFR_ERXTAILL, ERXTAIL);


#ifdef ENC_DEBUG
    ENC424DriverReadCtrlRegBanked8Bit(0x00, UbSFR_ERXTAILL, &retL);
    ENC424DriverReadCtrlRegBanked8Bit(0x00, UbSFR_ERXTAILH, &retH);
    retVal = (UInt16) retH << 8 | retL;
    PC_Debug(retVal, (UInt16*) "Read ERXTAIL ");
    PC_Debug(0x0D0A, (UInt16*) "\r\n");
#endif

    /////////////////////////////////////


    /*
     * Auto Negotiation
        Speed and Duplex modes are configured in the
        PHCON1 register (Register 12-1). The PHSTAT1,
        PHSTAT2 and PHSTAT3 registers (Registers 12-2
        through 12-4) provide additional information about the
        status of the link. The PHANA, PHANLPA and PHANE
        registers (Registers 12-5 through 12-7) contain
        information about auto-negotiation status and
        configuration.
     */

#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "W Enabling Receive packet...");
#endif

    //Setting ECON1<0>
    ENC424DriverEnableRX();

#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "\r\n");
#endif

    ENC424DriverReadCtrlRegBanked8Bit(0x00, UbSFR_ECON1L, &retL);
    ENC424DriverReadCtrlRegBanked8Bit(0x00, UbSFR_ECON1H, &retH);
    retVal = (UInt16) retH << 8 | retL;

#ifdef ENC_DEBUG
    PC_Debug(retVal, (UInt16*) "\t\t\tRead ECON1 ");
#endif
    if (retVal & 0x0001)
        PC_Debug(0x0D0A, (UInt16*) "\t\t\tRX is enabled.");
    else {
        PC_Debug(0x0D0A, (UInt16*) "\t\t\tRX is NOT enabled.");
        return -1;
    }
#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "\r\n");
#endif

    return 0;
}

SChar8 ENC424DriverEnableRX() {
    //    ENABLERX 1110 1000 Enables packet reception by setting RXEN (ECON1<0>
#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "W Enable RX ,never change ERXST while Rx is enabled.");
#endif
    PIC30FSPIWriteOpcode(0xE8);
    return 0;
}

SChar8 ENC424DriverDisableRX() {
    //    DISABLERX 1110 1010 Disables packet reception by clearing RXEN (ECON1<0>)
#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "W Disable RX ");
#endif
    PIC30FSPIWriteOpcode(0xEA);
    return 0;
}

SChar8 ENC424DriverEnableInterrupt() {

    //    //CLREIE 1110 1110 Disable Ethernet Interrupts by clearing INT (ESTAT<15>)
    //    PC_Debug(0x0D0A, (UInt16*) "W Disable INTerrupt (ESTAT<15>)");
    //    PIC30FSPIWriteOpcode(0xEE);
#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "W Clearing EIR");
#endif
    ENC424DriverBitClearBanked(0x03, UbSFR_EIRL, 0xFF);
    ENC424DriverBitClearBanked(0x03, UbSFR_EIRH, 0xFF);

#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "W Setting EIE ");
#endif
    ENC424DriverBitSetBanked(0x03, UbSFR_EIEL, 0x4F); // 0x884E); //RX INT,PHY link INT,INT Global,TX INT,
    ENC424DriverBitSetBanked(0x03, UbSFR_EIEH, 0x88); // 0x884E); //RX INT,PHY link INT,INT Global,TX INT,

    //SETEIE 1110 1100 Enable Ethernet Interrupts by setting INT (ESTAT<15>)
#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "W Enable INTerrupt (ESTAT<15>)");
#endif
    PIC30FSPIWriteOpcode(0xEC);
    return 0;
}

SChar8 ENC424DriverDisableInterrupt() {
#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "W Clearing EIE ");
#endif
    ENC424DriverBitClearBanked(0x03, UbSFR_EIEL, 0xFF);
    ENC424DriverBitClearBanked(0x03, UbSFR_EIEH, 0xFF);

    //CLREIE 1110 1110 Disable Ethernet Interrupts by clearing INT (ESTAT<15>)
#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "W Disable INTerrupt (ESTAT<15>)");
#endif
    PIC30FSPIWriteOpcode(0xEE);
    return 0;
}

/**
 * 16Bit writting register supported. MAC or MII registers
 * must be written as a whole 16-bit register, low byte first
 * (e.g., MACON1 must be written by first writing to MACON1L, * then MACON1H).
 * Suitable for writting to MAC registers.
 * @param BankNo
 * @param UbSFR_Reg
 * @param Value
 * @return
 */
SChar8 ENC424DriverWriteCtrlRegBanked16Bit(UChar8 BankNo, UChar8 UbSFR_Reg, UInt16 Value) {
    //Write Control Register(s) WCR 010a aaaa dddd dddd DDDD DDDD DDDD DDDD
    if (UbSFR_Reg >= UbSFR_EGPDATA) return -1;
    ////////////////////////////////////////////////////////////////////////////////////Test it for ETXST
    if (BankNo > 3) return -1;
    ENC424DriverWriteBankSelect(BankNo);

#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "W RegBanked16Bit");
#endif
    PIC30FSPIWriteTwoByte((UbSFR_Reg & 0x5F) | 0x40, Value);
    //    PC_Debug(((UbSFR_Reg << 8)& 0x5FFF) | (u8) Value, (u16*) "ENC424DriverWriteCtrlRegBanked16Bit Wrote ");
    //    PC_Debug(0x0D0A, (u16*) "\r\n");
    return 0;
}

SChar8 ENC424DriverReadCtrlRegBanked16Bit(UChar8 BankNo, UChar8 UbSFR_Reg, UInt16* RetVal) {
    //RCR 000a aaaa xxxx xxxx XXXX XXXX XXXX XXXX
    if (UbSFR_Reg > UbSFR_EGPDATA) return -1;

    if (BankNo > 3) return -1;
    ENC424DriverWriteBankSelect(BankNo);
    //    PC_Debug(((u16) (UbSFR_Reg & 0x1F) << 8), (u16*) "Read CMD ((u16) (UbSFR_Reg & 0x1F) << 8)");
#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "R RegBanked16Bit Read ");
#endif
    PIC30FSPIReadTwoByte((UbSFR_Reg & 0x1F), RetVal);
    //    PC_Debug(*RetVal, (u16*) "ENC424DriverReadCtrlRegBanked16Bit Read ");
    //    PC_Debug(0x0D0A, (u16*) "\r\n");
    return 0;
}

/**
 * MAC and MII reg not supported
 * @param BankNo
 * @param UbSFR_Reg
 * @param Value
 * @return returns zero if success.
 */
SChar8 ENC424DriverWriteCtrlRegBanked8Bit(UChar8 BankNo, UChar8 UbSFR_Reg, UChar8 Value) {
    //Write Control Register(s) WCR 010a aaaa dddd dddd DDDD DDDD DDDD DDDD
    if ((UbSFR_Reg >= UbSFR_MACON1L && UbSFR_Reg <= UbSFR_MISTATH) || UbSFR_Reg > UbSFR_EGPDATA) return -1;

    if (BankNo > 3) return -1;
    ENC424DriverWriteBankSelect(BankNo);
#ifdef ENC_DEBUG
    //    PC_Debug(((u16) ((UbSFR_Reg & 0x5F) | 0x40) << 8) | Value, (u16*) "Write CMD ((u16) ((UbSFR_Reg & 0x5F) | 0x40) << 8)  | Value");
    PC_Debug(0x0D0A, (UInt16*) "W RegBanked8Bit Wrote ");
    //    PC_Debug(0x0D0A, (u16*) "\r\n");
#endif
    PIC30FSPIWriteAByte((UbSFR_Reg & 0x5F) | 0x40, Value);

    return 0;
}

/**
 * MAC and MII reg not supported
 * </br>Read low byte first to have valid data
 * @param BankNo
 * @param UbSFR_Reg
 * @param RetVal
 * @return returns zero if success.
 */
SChar8 ENC424DriverReadCtrlRegBanked8Bit(UChar8 BankNo, UChar8 UbSFR_Reg, UChar8* RetVal) {
    //    Read Control Register(s) RCR 000a aaaa xxxx xxxx XXXX XXXX XXXX XXXX
    if (UbSFR_Reg >= UbSFR_EGPDATA) return -1;
    if (BankNo > 3) return -1;
    ENC424DriverWriteBankSelect(BankNo);
#ifdef ENC_DEBUG
    //    PC_Debug(((u16) (UbSFR_Reg & 0x1F) << 8), (u16*) "Read CMD ((u16) (UbSFR_Reg & 0x1F) << 8)");
    PC_Debug(0x0D0A, (UInt16*) "R RegBanked8Bit Read ");
    //    PC_Debug(0x0D0A, (u16*) "\r\n");
#endif
    PIC30FSPIReadAByte((UbSFR_Reg & 0x1F), RetVal);

    return 0;
}

SChar8 ENC424DriverWritePHY_REG(UInt16 PHY_Reg, UInt16 Value) {

    //    UInt16 ret = 0;
    ENC424DriverWriteCtrlRegBanked16Bit(0x02, UbSFR_MIREGADRL, 0x0100 | PHY_Reg); //Make sure to also set reserved bit 8 of this register.
    ENC424DriverWriteCtrlRegBanked16Bit(0x03, UbSFR_MIWRL, Value);
    do {
        __delay_us(d25us);
        __delay_us(d25us);
        ENC424DriverReadCtrlRegBanked8Bit(0x03, UbSFR_MISTATL, &retL);
        ENC424DriverReadCtrlRegBanked8Bit(0x03, UbSFR_MISTATH, &retH);
    } while (retL & 0x01);
    return 0;
}

SChar8 ENC424DriverReadPHY_REG(UInt16 PHY_Reg, UInt16* RetVal) {
    //can't use bit Set , bit clr for M regs
    //    UInt16 ret = 0, retL = 0, retH = 0;
    ENC424DriverWriteCtrlRegBanked16Bit(0x02, UbSFR_MIREGADRL, 0x0100 | PHY_Reg); //Make sure to also set reserved bit 8 of this register.
    ENC424DriverWriteCtrlRegBanked16Bit(0x02, UbSFR_MICMDL, 0x0001);
    do {
        __delay_us(d25us);
        __delay_us(d25us);
        ENC424DriverReadCtrlRegBanked8Bit(0x03, UbSFR_MISTATL, &retL);
        ENC424DriverReadCtrlRegBanked8Bit(0x03, UbSFR_MISTATH, &retH);
        retVal = (UInt16) retH << 8 | retL;
    } while (retVal & 0x0001);
    ENC424DriverWriteCtrlRegBanked16Bit(0x02, UbSFR_MICMDL, 0x0000);
    ENC424DriverReadCtrlRegBanked8Bit(0x03, UbSFR_MIRDL, &retL); // For 8-bit interfaces, the order that these bytes are read is unimportant.
    ENC424DriverReadCtrlRegBanked8Bit(0x03, UbSFR_MIRDH, &retH); // For 8-bit interfaces, the order that these bytes are read is unimportant.

    *RetVal = ((UInt16) retH << 8) | retL;
    return 0;
}



/*
TODO: Write all SRAM buffer by 0, initialize.

TODO: Auto-negotiation
Typically, when using auto-negotiation, users should write 0x05E1 to PHANA
to advertise flow control capability. Only special test
code, such as when attempting to do loopback tests,needs other settings in the PHY to be reconfigured.

TODO: HalfDuplex-FullDuplex

 * 
 refer to Section 12.0 “Speed/Duplex Configuration and Auto-Negotiation”.
 *
 For Half-Duplex mode:
• Verify that DEFER (MACON2<14>), BPEN
(MACON2<13>) and NOBKOFF (MACON2<12>)
are set correctly. These bits only apply when
operating in Half-Duplex mode; most applications
do not need to modify these settings from their
power-on defaults. For IEEE 802.3 compliance,
keep the DEFER bit set.
• Configure the Non-Back-to-Back Inter-Packet
Gap register, MAIPG (Register 8-5). Most applications
program this register to 12h, which selects
maximum performance while complying with the
IEEE 802.3 IPG previously specified.
• Set the MAXRET<3:0> (MACLCON<3:0>) bits to
select the maximum number of retransmission
attempts after a collision is detected. Most
applications do not need to change this from the
default value.
For Full-Duplex mode:
• Configure the low byte of the Non-Back-to-Back
Inter-Packet Gap register, MAIPGL. Most applications
program this register to 12h, which selects
maximum performance while complying with the
IEEE 802.3 IPG previously specified.

 */
