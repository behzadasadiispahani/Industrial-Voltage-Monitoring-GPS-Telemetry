/* 
 * File:   IP.h
 * Author: Behzad
 *
 * Created on 23 October 2016, 16:32
 */

#ifndef IP_H
#define	IP_H

#ifdef	__cplusplus
extern "C" {
#endif

#include "def.h"
#include "Debug.h"
#include "ExternVars.h"

    SChar8 IPPacketPrepare(UChar8 Buff[], UInt16 BufLen, UInt16* Offset, UInt16 * wroteCount);
    SChar8 IPCalcChecksum(UChar8* buffer, UInt16 count, UInt16* crc);
    SChar8 IPTranslatePacket(UChar8* buf, UInt16 BufLen);

    SChar8 IPSwap64(UInt64* Value);
    SChar8 IPSwap32(UInt32* Value);
    SChar8 IPSwap16(UInt16* Value);

    typedef struct _IP_HEADER {
        // don't order , becaus of CRC Calculator
        UChar8 VersionIHL;
        UChar8 TypeOfService;
        UInt16 TotalLength;
        UInt16 Identification;
        UInt16 FragmentInfo;
        UChar8 TimeToLive;
        UChar8 Protocol;
        UInt16 HeaderChecksum;
        UInt32 SourceAddress;
        UInt32 DestAddress;
    } IP_HEADER;



#ifdef	__cplusplus
}
#endif

#endif	/* IP_H */

