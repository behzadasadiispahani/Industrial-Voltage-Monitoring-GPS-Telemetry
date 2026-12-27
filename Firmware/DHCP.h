/* 
 * File:   DCHCP.h
 * Author: Behzad
 *
 * Created on 19 October 2016, 20:18
 */

#ifndef DCHCP_H
#define	DCHCP_H

#ifdef	__cplusplus
extern "C" {
#endif

#include "def.h"
#include "Ethernet.h"
#include "IP.h"
#include "ExternVars.h"

    //

#define          DHCP_MAGIC                                     0x63825363


#define          DHCP_OP_REQ_MES                                0x01

#define          DHCP_DISCOVER_MES                              0x01
#define          DHCP_OFFER_MES                                 0x02
#define          DHCP_REQUEST_MES                               0x03
#define          DHCP_DECLINE_MES                               0x04
#define          DHCP_ACK_MES                                   0x05
#define          DHCP_NACK_MES                                  0x06
#define          DHCP_RELEASE_MES                               0x07
#define          DHCP_INFORMATIONAL_MES                         0x08

#define          DHCP_HTYPE_ETHERNET                            0x01

    typedef struct _DHCP_HEADER {
        UChar8 OP;
        UChar8 HTYPE; //medium used is ethernet
        UChar8 HLEN; //because an ethernet address (MAC address) is 6 octets long
        UChar8 HOPS;
        UInt32 XID;
        UInt16 SECS;
        UInt16 FLAGS;
        UInt32 CIADDR; //Client IP Address
        UInt32 YIADDR; //Your IP Address
        UInt32 SIADDR; //Server IP Address
        UInt32 GIADDR; //Gateway IP Address
        UInt32 CHIADDR1; //Client Hardware Address       //MAC Address
        UInt32 CHIADDR2; //Client Hardware Address       //MAC Address
        UInt32 CHIADDR3; //Client Hardware Address       //MAC Address
        UInt32 CHIADDR4; //Client Hardware Address       //MAC Address
        //        UChar8 AddOpt[192]; /*Additional Options 192byte*/
        UChar8 ServerHostName[64];
        UChar8 Filename[128]; //
        UInt32 Magic; //Magic Cookie
        UChar8 Options[60]; //64Byte

        //        UChar8 SName[64]; //Client Hardware Address       //MAC Address
        //        UChar8 File[128]; //Client Hardware Address       //MAC Address

    } DHCP_HEADER;


    //
    //    SChar8 DHCPEthernetLayerPacketPrepare(UChar8 Buff[], UInt16 BufLen, UInt16* Offset);
    //    SChar8 DHCPIPLayerPacketPrepare(UChar8 Buff[], UInt16 BufLen, UInt16* Offset);
    //    SChar8 DHCPDiscovery(UChar8 Buff[], UInt16 BufLen, UInt16* Offset);
    //    SChar8 DHCPEthernetCalcIPChecksum(UChar8* buffer, UInt16 count, UInt16* crc);
    //

    SChar8 DHCPARPReq(UChar8 Buff[], UInt16 BufLen, UInt16* Offset, UInt16 * wroteCount);
    SChar8 DHCPARPResp(UChar8 Buff[], UInt16 BufLen, UInt16* Offset, UInt16 * wroteCount);

    SChar8 DHCPDiscover(UChar8 Buff[], UInt16 BufLen, UInt16* Offset, UInt16 * wroteCount);
    SChar8 DHCPRequest(UChar8 Buff[], UInt16 BufLen, UInt16* Offset, UInt16 * wroteCount);
    SChar8 DHCPTranslatePacket(UChar8* buf, UInt16 BufLen);


#ifdef	__cplusplus
}
#endif

#endif	/* DCHCP_H */

