/* 
 * File:   ExternVars.h
 * Author: Behzad
 *
 * Created on 18 November 2016, 01:35
 */

#ifndef EXTERNVARS_H
#define	EXTERNVARS_H

#ifdef	__cplusplus
extern "C" {
#endif
#include "def.h"
    //////////////////////////////////////BUFPTR////////////////////////////////
    extern volatile UChar8* bufPtr;
    extern volatile UInt16* buflenPtr;
    extern volatile UInt16* bufoffsetPtr;
    //////////////////////////////////////DateTime//////////////////////////////
    extern volatile UInt64 DateTimeNow;
    extern volatile UInt16 mSecCounter;
    extern volatile UInt16 fiveSecCounter;
    extern volatile UChar8 ADCReady;
    extern volatile UChar8 ADCSampleNumber;

    //////////////////////////////////////RxTxPointer///////////////////////////
    extern volatile UInt16 NextRxPacketPointer;
    extern volatile UInt16 NextTxPacketPointer;

    //////////////////////////////////////Ethernet//////////////////////////////
    extern volatile UInt64 EthMyMAC;
    extern volatile UInt64 EthSourceMAC;
    extern volatile UInt64 EthDestinationMAC;
    extern volatile UInt16 EthTypeLen;

    //////////////////////////////////////IP////////////////////////////////////
    extern volatile UInt32 IPMyIP;
    extern volatile UInt32 IPSourceIP;
    extern volatile UInt32 IPDestinationIP;
    extern volatile UInt16 IPProtocol;
    extern volatile UInt16 IPIdentifier;

    //////////////////////////////////////UDP///////////////////////////////////
    extern volatile UInt16 UDPSourcePort;
    extern volatile UInt16 UDPDestinationPort;

    //////////////////////////////////////DHCP//////////////////////////////////
    extern volatile UInt32 DHCP_Magic;
    extern volatile UChar8 DHCP_Last_State;

    extern volatile UInt32 DHCP_XID;

    extern volatile UInt32 DHCP_ClientIP;
    extern volatile UInt32 DHCP_YourIP;
    extern volatile UInt32 DHCP_ServerIP;
    extern volatile UInt32 DHCP_GatewayIP;

    extern volatile UInt32 DHCP_DNSIP;
    extern volatile UInt32 DHCP_RouterIP;
    extern volatile UInt32 DHCP_SubnetIP;
    extern volatile UInt64 DHCP_Host;







    //////////////////////////////////////OTHER/////////////////////////////////
    extern UChar8 buf[REC_BUFLEN];
    extern volatile UInt16 dummy;
    extern volatile UChar8 DataAvailable;



#ifdef	__cplusplus
}
#endif

#endif	/* EXTERNVARS_H */

