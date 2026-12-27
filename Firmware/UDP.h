/* 
 * File:   UDP.h
 * Author: Behzad
 *
 * Created on 23 October 2016, 13:03
 */

#ifndef UDP_H
#define	UDP_H

#ifdef	__cplusplus
extern "C" {
#endif
#include "def.h"
#include "IP.h"
#include "Debug.h"
#include "ExternVars.h"

    typedef struct _UDP_HEADER {
        UInt16 SourcePort;
        UInt16 DestinationPort;
        UInt16 Len;
        UInt16 CheckSum;

    } UDP_HEADER;

    SChar8 UDPPacketPrepare(UChar8 Buff[], UInt16 BufLen, UInt16* Offset, UInt16 * wroteCount);
    SChar8 UDPTranslatePacket(UChar8* buf, UInt16 BufLen);
    SChar8 UDPCalcChecksum(UChar8* buffer, UInt16 count, UInt16* crc);

#ifdef	__cplusplus
}
#endif

#endif	/* UDP_H */

