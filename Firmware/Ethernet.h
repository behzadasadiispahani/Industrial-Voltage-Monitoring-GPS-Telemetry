/* 
 * File:   TCPIP.h
 * Author: Behzad
 *
 * Created on 11 October 2016, 11:21
 */

#ifndef TCPIP_H
#define	TCPIP_H

#ifdef	__cplusplus
extern "C" {
#endif

#include "def.h"
#include "ENC424J600.h"
#include "ExternVars.h"

    
    SChar8 EthernetPacketPrepare(UChar8 Buff[], UInt16 BufLen, UInt16* Offset, UInt16 * wroteCount);
    SChar8 EthernetTranslatePacket(UChar8* Buff, UInt16 BufLen);
    //#include "tcpip_config.h"

    typedef struct _ETHERNET_HEADER {
        UInt64 MyMacAddress;
        UInt64 DestMacAddress;
        UInt16 TypeLen;

    } ETHNET_HEADER;

#ifdef	__cplusplus
}
#endif

#endif	/* TCPIP_H */

