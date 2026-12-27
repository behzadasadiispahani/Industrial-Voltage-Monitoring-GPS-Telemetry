/* 
 * File:   ENC424J600.h
 * Author: Behzad
 *
 * Created on 11 October 2016, 11:15
 */

#ifndef ENC424J600_H
#define	ENC424J600_H

#ifdef	__cplusplus
extern "C" {
#endif

#include "def.h"
#include "ENC424J600Driver.h"
#include "ENC424VW.h"
#include "Debug.h"
#include "ExternVars.h"


    ////////////////////////////////////////////////////////////////////////////

    ////////////////////////////////////////////////////////////////////////////
    SChar8 ENC424Startup();
    SChar8 ENC424Init();
    SChar8 ENC424ResetInterrupt();
    ////////////////////////////////////////////////////////////////////////////
    SChar8 ENC424ReceivedPacket(UChar8 * Buf, UInt16* Len);
    SChar8 ENC424ReadSRAM_RXAllPacket(UChar8 * Buf, UInt16* Len);
    SChar8 ENC424ReadSRAM_RXPacket(UChar8 * Buf, UInt16* Len);
    SChar8 ENC424ChangeRXConfig(UInt16 RxFilter, UInt16 IsPassAllEnable);
    SChar8 ENC424ReadRXALLBuffer();
    SChar8 ENC424ResetRXBuffer();
    ////////////////////////////////////////////////////////////////////////////
    SChar8 ENC424SendPacketToSRAM(UInt16 TxPointer, UChar8 * Buf, UInt16 Len);
    SChar8 ENC424Transmit(UInt16 TxPointer, UInt16* Len);
    SChar8 ENC424WriteToTXSRAM(UInt16 TxPointer, UChar8* Buf, UInt16 BufLen);
    SChar8 ENC424ActiveTX(UInt16 TxPointer, UInt16 TxLen);
    SChar8 ENC424ReadTXSTAT(UInt16* RetVal);
    SChar8 ENC424TransmitedByteCount(UInt16* RetVal);
    ////////////////////////////////////////////////////////////////////////////
    SChar8 ENC424ReadEIR(UInt16* RetVal);
    SChar8 ENC424ReadESTAT(UInt16* RetVal);
    SChar8 ENC424ReadMACAddress(UInt64* MACAddress);
    ////////////////////////////////////////////////////////////////////////////
    SChar8 ENC424ReadPHY_REG();
    SChar8 ENC424WritePHY_REG();
    ////////////////////////////////////////////////////////////////////////////


    //#define                 ERXST                   0x2800                  //Start point of Rx received buff, RX buff is equal to 14KB
#define                 ERXST                   0x3800                  //Start point of Rx received buff, RX buff is equal to 10KB
#define                 ERXND                   0x5FFF

#define                 EGPST                   0x0000                  //Start of General Purpose Buffer, GP buff is equal to 14KB
#define                 EGPND                   (ERXST - 1)               //End of General Purpose Buffer


#define                 ETXST                   (EGPST + 0x0008)          //Start of TX buff from GP Buff, 9 BYTE GAP.
#define                 ETXND                   (ETXST + (0x0400 * 9))    //End of TX buff from GP Buff, about 4 KB.
#define                 ETXDATAST               (ETXST + (0x0400*2))        //Start of TX DATA


#define                 EUDAST                  (ETXND + 0x0008)          //Start of User Defined buff  from GP Buff, 8 BYTE GAP.
#define                 EUDAND                  (EUDAST + (0x0400 * 4))   //End of User Defined Buff from GP Buff, about 4 KB


#define                 DESTINY_IP_ST           (EUDAND + 0x0008)
#define                 DESTINY_IP_ND           (DESTINY_IP_ST + 0x00C0)  //End of Destination IP buff from GP Buff, 6 Byte * 32, to save 32 destination IP address




#ifdef	__cplusplus
}
#endif

#endif	/* ENC424J600_H */

