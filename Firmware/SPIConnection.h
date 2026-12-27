/* 
 * File:   SPIConnection.h
 * Author: Behzad
 *
 * Created on 09 October 2016, 01:11
 */

#ifndef SPICONNECTION_H
#define	SPICONNECTION_H

#ifdef	__cplusplus
extern "C" {
#endif

#include "def.h"
#include "Debug.h"
#include "ExternVars.h"
#define                 d25us        25
#define                 d100u       100

    SChar8 PIC30FSPIInit(void);

    void PIC30FSPIWriteOpcode(UChar8 vOpcode);
    void PIC30FSPIWriteAByte(UChar8 vOpcode, UChar8 wData);
    void PIC30FSPIWriteTwoByte(UChar8 vOpcode, UInt16 wData);
    void PIC30FSPIWriteThreeByte(UChar8 vOpcode, UInt32 dwData);
    void PIC30FSPIWriteNByte(UChar8 vOpcode, UChar8* vData, UInt16 vDataLen);
    void PIC30FSPIReadAByte(UChar8 vOpcode, UChar8* vData);
    void PIC30FSPIReadTwoByte(UChar8 vOpcode, UInt16* vData);
    void PIC30FSPIReadNByte(UChar8 vOpcode, UChar8* vData, UInt16 vDataLen);


    //    SChar8 PIC30F4011SPIWriteSByte(UInt16 Cmd);
    //    SChar8 PIC30F4011SPIReadSByte(UInt16 Cmd, UInt16* Value);
    //    SChar8 PIC30F4011SPIWriteNByte16Bit(UInt16 Cmd, UInt16 Value);
    //    SChar8 PIC30F4011SPIReadNByte16Bit(UInt16 Cmd, UInt16* RetVal);
    //    SChar8 PIC30F4011SPIWriteNByte8Bit(UInt16 Cmd, UInt16 Value);
    //    SChar8 PIC30F4011SPIReadNByte8Bit(UInt16 Cmd, UInt16* RetVal);
    //
    //
    //
    //    SChar8 PIC30F4011SPIReadVW(UInt16 Cmd, UInt16* Value);
    //    SChar8 PIC30F4011SPIWriteVW(UInt16 Cmd, UInt16 Value);
    //
    //
    //    SChar8 PIC30F4011SPIWriteVW22(UInt16 cmd, UChar8* wValue, UInt16 len);
    //    SChar8 PIC30F4011SPIReadVW22(UInt16 cmd, UChar8* rValue, UInt16 len);
#ifdef	__cplusplus
}
#endif

#endif	/* SPICONNECTION_H */

