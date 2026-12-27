/* 
 * File:   ENC424J.h
 * Author: Behzad
 *
 * Created on 20 September 2016, 00:45
 */

#ifndef ENC424J_H
#define	ENC424J_H

#ifdef	__cplusplus
extern "C" {
#endif



#include "def.h"
#include "SPIConnection.h"
#include "Debug.h"
#include "ENC424J600.h"
#include "ExternVars.h"
    /*
     Function Header
     */
    SChar8 ENC424DriverStartup();
    SChar8 ENC424DriverInit();

    SChar8 ENC424DriverResetPHY();
    SChar8 ENC424DriverResetInterrupt();
    SChar8 ENC424DriverSystemReset();

    SChar8 ENC424DriverReadBankSelect(UChar8 *Bank);
    SChar8 ENC424DriverWriteBankSelect(UChar8 Bank);

    SChar8 ENC424DriverBitSetBanked(UChar8 BankNo, UInt16 UbSFR_Reg, UInt16 Value);
    SChar8 ENC424DriverBitClearBanked(UChar8 BankNo, UInt16 UbSFR_Reg, UInt16 Value);

    SChar8 ENC424DriverPacketCountDecrement();
    SChar8 ENC424DriverEnableTX();
    SChar8 ENC424DriverConfigurInitRX();
    SChar8 ENC424DriverEnableRX();
    SChar8 ENC424DriverDisableRX();
    SChar8 ENC424DriverEnableInterrupt();
    SChar8 ENC424DriverDisableInterrupt();


    SChar8 ENC424DriverWriteCtrlRegBanked16Bit(UChar8 BankNo, UChar8 UbSFR_Reg, UInt16 Value);
    SChar8 ENC424DriverReadCtrlRegBanked16Bit(UChar8 BankNo, UChar8 UbSFR_Reg, UInt16* RetVal);
    SChar8 ENC424DriverWriteCtrlRegBanked8Bit(UChar8 BankNo, UChar8 UbSFR_Reg, UChar8 Value);
    SChar8 ENC424DriverReadCtrlRegBanked8Bit(UChar8 BankNo, UChar8 UbSFR_Reg, UChar8* RetVal);

    SChar8 ENC424DriverWriteCtrlRegUnbanked16Bit(UChar8 UbSFR_Reg, UInt16 Value); // write low byte first
    SChar8 ENC424DriverReadCtrlRegUnbanked16Bit(UChar8 UbSFR_Reg, UInt16* RetVal); // Read low byte first
    SChar8 ENC424DriverWriteCtrlRegUnbanked8Bit(UChar8 UbSFR_Reg, UChar8 Value); // write low byte first
    SChar8 ENC424DriverReadCtrlRegUnbanked8Bit(UChar8 UbSFR_Reg, UInt16* RetVal); // Read low byte first


    SChar8 ENC424DriverWritePHY_REG(UInt16 PHY_Reg, UInt16 Value);
    SChar8 ENC424DriverReadPHY_REG(UInt16 PHY_Reg, UInt16* RetVal);


#define                 ERXST                        0x3800
#define                 ERXND                        0x5FFF
#define                 ERXTAIL                      ERXND -1
    //  For Banked SFR -> if(UbSFR > 0x1f) UbSFR - 0x20

#define                UbSFR_ETXSTL                   0x00
#define                UbSFR_ETXSTH                   0x01
#define                UbSFR_ETXLENL                  0x02
#define                UbSFR_ETXLENH                  0x03
#define                UbSFR_ERXSTL                   0x04
#define                UbSFR_ERXSTH                   0x05
#define                UbSFR_ERXTAILL                 0x06
#define                UbSFR_ERXTAILH                 0x07
#define                UbSFR_ERXHEADL                 0x08
#define                UbSFR_ERXHEADH                 0x09
#define                UbSFR_EDMASTL                  0x0A
#define                UbSFR_EDMASTH                  0x0B
#define                UbSFR_EDMALENL                 0x0C
#define                UbSFR_EDMALENH                 0x0D
#define                UbSFR_EDMADSTL                 0x0E
#define                UbSFR_EDMADSTH                 0x0F
#define                UbSFR_EDMACSL                  0x10
#define                UbSFR_EDMACSH                  0x11
#define                UbSFR_ETXSTATL                 0x12
#define                UbSFR_ETXSTATH                 0x13
#define                UbSFR_ETXWIREL                 0x14
#define                UbSFR_ETXWIREH                 0x15
#define                UbSFR_EUDASTL                  0x16
#define                UbSFR_EUDASTH                  0x17
#define                UbSFR_EUDANDL                  0x18
#define                UbSFR_EUDANDH                  0x19
#define                UbSFR_ESTATL                   0x1A
#define                UbSFR_ESTATH                   0x1B
#define                UbSFR_EIRL                     0x1C
#define                UbSFR_EIRH                     0x1D
#define                UbSFR_ECON1L                   0x1E
#define                UbSFR_ECON1H                   0x1F

#define                UbSFR_EHT1L                    0x20
#define                UbSFR_EHT1H                    0x21
#define                UbSFR_EHT2L                    0x22
#define                UbSFR_EHT2H                    0x23
#define                UbSFR_EHT3L                    0x24
#define                UbSFR_EHT3H                    0x25
#define                UbSFR_EHT4L                    0x26
#define                UbSFR_EHT4H                    0x27
#define                UbSFR_EPMM1L                   0x28
#define                UbSFR_EPMM1H                   0x29
#define                UbSFR_EPMM2L                   0x2A
#define                UbSFR_EPMM2H                   0x2B
#define                UbSFR_EPMM3L                   0x2C
#define                UbSFR_EPMM3H                   0x2D
#define                UbSFR_EPMM4L                   0x2E
#define                UbSFR_EPMM4H                   0x2F
#define                UbSFR_EPMCSL                   0x30
#define                UbSFR_EPMCSH                   0x31
#define                UbSFR_EPMOL                    0x32
#define                UbSFR_EPMOH                    0x33
#define                UbSFR_ERXFCONL                 0x34
#define                UbSFR_ERXFCONH                 0x35
    //                 UbSFR_EUDASTL                  0x36
    //                 UbSFR_EUDASTH                  0x37
    //                 UbSFR_EUDANDL                  0x38
    //                 UbSFR_EUDANDH                  0x39
    //                 UbSFR_ESTATL                   0x3A
    //                 UbSFR_ESTATH                   0x3B
    //                 UbSFR_EIRL                     0x3C
    //                 UbSFR_EIRH                     0x3D
    //                 UbSFR_ECON1L                   0x3E
    //                 UbSFR_ECON1H                   0x3F

#define                UbSFR_MACON1L                  0x40
#define                UbSFR_MACON1H                  0x41
#define                UbSFR_MACON2L                  0x42
#define                UbSFR_MACON2H                  0x43
#define                UbSFR_MABBIPGL                 0x44
#define                UbSFR_MABBIPGH                 0x45
#define                UbSFR_MAIPGL                   0x46
#define                UbSFR_MAIPGH                   0x47
#define                UbSFR_MACLCONL                 0x48
#define                UbSFR_MACLCONH                 0x49
#define                UbSFR_MAMXFLL                  0x4A
#define                UbSFR_MAMXFLH                  0x4B
    //                 UbSFR_Reserved                 0x4C
    //                 UbSFR_Reserved                 0x4D
    //                 UbSFR_Reserved                 0x4E
    //                 UbSFR_Reserved                 0x4F
    //                 UbSFR_Reserved                 0x50
    //                 UbSFR_Reserved                 0x51
#define                UbSFR_MICMDL                   0x52
#define                UbSFR_MICMDH                   0x53
#define                UbSFR_MIREGADRL                0x54
#define                UbSFR_MIREGADRH                0x55
    //                 UbSFR_EUDASTL                  0x56
    //                 UbSFR_EUDASTH                  0x57
    //                 UbSFR_EUDANDL                  0x58
    //                 UbSFR_EUDANDH                  0x59
    //                 UbSFR_ESTATL                   0x5A
    //                 UbSFR_ESTATH                   0x5B
    //                 UbSFR_EIRL                     0x5C
    //                 UbSFR_EIRH                     0x5D
    //                 UbSFR_ECON1L                   0x5E
    //                 UbSFR_ECON1H                   0x5F

#define                UbSFR_MAADR3L                  0x60
#define                UbSFR_MAADR3H                  0x61
#define                UbSFR_MAADR2L                  0x62
#define                UbSFR_MAADR2H                  0x63
#define                UbSFR_MAADR1L                  0x64
#define                UbSFR_MAADR1H                  0x65
#define                UbSFR_MIWRL                    0x66
#define                UbSFR_MIWRH                    0x67
#define                UbSFR_MIRDL                    0x68
#define                UbSFR_MIRDH                    0x69
#define                UbSFR_MISTATL                  0x6A
#define                UbSFR_MISTATH                  0x6B
#define                UbSFR_EPAUSL                   0x6C
#define                UbSFR_EPAUSH                   0x6D
#define                UbSFR_ECON2L                   0x6E
#define                UbSFR_ECON2H                   0x6F
#define                UbSFR_ERXWML                   0x70
#define                UbSFR_ERXWMH                   0x71
#define                UbSFR_EIEL                     0x72
#define                UbSFR_EIEH                     0x73
#define                UbSFR_EIDLEDL                  0x74
#define                UbSFR_EIDLEDH                  0x75
    //                 UbSFR_EUDASTL                  0x76
    //                 UbSFR_EUDASTH                  0x77
    //                 UbSFR_EUDANDL                  0x78
    //                 UbSFR_EUDANDH                  0x79
    //                 UbSFR_ESTATL                   0x7A
    //                 UbSFR_ESTATH                   0x7B
    //                 UbSFR_EIRL                     0x7C
    //                 UbSFR_EIRH                     0x7D
    //                 UbSFR_ECON1L                   0x7E
    //                 UbSFR_ECON1H                   0x7F

#define                UbSFR_EGPDATA                  0x80
    //                 UbSFR_Reserved                 0x81
#define                UbSFR_ERXDATA                  0x82
    //                 UbSFR_Reserved                 0x83
#define                UbSFR_EUDADATA                 0x84
    //                 UbSFR_Reserved                 0x85
#define                UbSFR_EGPRDPTL                 0x86
#define                UbSFR_EGPRDPTH                 0x87
#define                UbSFR_EGPWRPTL                 0x88
#define                UbSFR_EGPWRPTH                 0x89
#define                UbSFR_ERXRDPTL                 0x8A
#define                UbSFR_ERXRDPTH                 0x8B
#define                UbSFR_ERXWRPTL                 0x8C
#define                UbSFR_ERXWRPTH                 0x8D
#define                UbSFR_EUDARDPTL                0x8E
#define                UbSFR_EUDARDPTH                0x8F
#define                UbSFR_EUDAWRPTL                0x90
#define                UbSFR_EUDAWRPTH                0x91
    //                 UbSFR_Reserved                 0x92
    //                 UbSFR_Reserved                 0x93
    //                 UbSFR_Reserved                 0x94
    //                 UbSFR_Reserved                 0x95
    //                 UbSFR_Reserved                 0x96
    //                 UbSFR_Reserved                 0x97
    //                 UbSFR_Reserved                 0x98
    //                 UbSFR_Reserved                 0x99
    //                 UbSFR_Reserved                 0x9A
    //                 UbSFR_Reserved                 0x9B
    //                 UbSFR_Reserved                 0x9C
    //                 UbSFR_Reserved                 0x9D
    //                 UbSFR_—                       0x9E
    //                 UbSFR_—                       0x9F



#define               PHY_PHCON1                         0x00
#define               PHY_PHSTAT1                        0x01
#define               PHY_PHANA                          0x04
#define               PHY_PHANLPA                        0x05
#define               PHY_PHANE                          0x06
#define               PHY_PHCON2                         0x11
#define               PHY_PHSTAT2                        0x1B
#define               PHY_PHSTAT3                        0x1F




#ifdef	__cplusplus
}
#endif

#endif	/* ENC424J_H */

