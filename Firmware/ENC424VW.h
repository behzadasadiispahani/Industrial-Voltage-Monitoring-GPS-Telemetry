/* 
 * File:   ENC424VW.h
 * Author: Behzad
 *
 * Created on 31 October 2016, 23:15
 */

#ifndef ENC424VW_H
#define	ENC424VW_H

#ifdef	__cplusplus
extern "C" {
#endif

#include "def.h"
#include "SPIConnection.h"
#include "Debug.h"
#include "ENC424J600.h"
#include "ExternVars.h"


    SChar8 ENC424VWWriteSRAM_EGPDATA(UChar8* Buf, UInt16 BufLen);
    SChar8 ENC424VWReadSRAM_EGPDATA(UChar8* Buf, UInt16 BufLen);
    SChar8 ENC424VWWriteSRAM_ERXDATA(UChar8* Buf, UInt16 BufLen);
    SChar8 ENC424VWReadSRAM_ERXDATA(UChar8 * Buf, UInt16 Len);
    SChar8 ENC424VWWriteSRAM_EUDADATA(UChar8* Buf, UInt16 BufLen);
    SChar8 ENC424VWReadSRAM_EUDADATA(UChar8* Buf, UInt16 BufLen);
    ///////////////////////////////////////////////////////////////////////////////
    ///////////////////////////////////////////////////////////////////////////////
    ///////////////////////////////////////////////////////////////////////////////
    ///////////////////////////////////////////////////////////////////////////////
    SChar8 ENC424VWWriteSRAM_GeneralBufReadPT(UInt16 Value);
    SChar8 ENC424VWReadSRAM_GeneralBufReadPT(UInt16* RetVal);
    SChar8 ENC424VWWriteSRAM_GeneralBufWritePT(UInt16 Value);
    SChar8 ENC424VWReadSRAM_GeneralBufWritePT(UInt16* RetVal);
    SChar8 ENC424VWWriteSRAM_RXBufReadPT(UInt16 Value);
    SChar8 ENC424VWReadSRAM_RXBufReadPT(UInt16* RetVal);
    SChar8 ENC424VWWriteSRAM_RXBufWritePT(UInt16 Value);
    SChar8 ENC424VWReadSRAM_RXBufWritePT(UInt16* RetVal);
    SChar8 ENC424VWWriteSRAM_UDABufReadPT(UInt16 Value);
    SChar8 ENC424VWReadSRAM_UDABufReadPT(UInt16* RetVal);
    SChar8 ENC424VWWriteSRAM_UDABufWritePT(UInt16 Value);
    SChar8 ENC424VWReadSRAM_UDABufWritePT(UInt16* RetVal);
    ///////////////////////////////////////////////////////////////////////////////
    ///////////////////////////////////////////////////////////////////////////////
    ///////////////////////////////////////////////////////////////////////////////
    ///////////////////////////////////////////////////////////////////////////////
   


#ifdef	__cplusplus
}
#endif

#endif	/* ENC424VW_H */

