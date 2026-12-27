
#include "Ethernet.h"


#include "IP.h"


// * Start of Stream/Preamble                                           // By Device
// *
// * SFD - Start-Of-Frame Delimiter                                     // By Device
// *
// * DA - Destination Address,                                          // By Controller
// *
// * SA - Source Address                                                // By Device
// *
// * Type/Length - Type of Packet or the Length of the Packet           // By Controller          --> 0x8000 TCP      --> 0x88F7 PTP
// *
// * Data - Packet Payload                                              // By Controller
// *
// * Padding -                                                          // By Device
// *
// * FCS - Frame Check Sequence – CRC                                   // By Device
// *


/***********************************
 * RAM variables
 */
//0x88F7 PTP
//0x876B TCPIP
//0x0800  IPv4

//unsigned char myMacAddr[6] = {0x00, 0x14, 0xA5, 0x76, 0x19, 0x3f}; // my MAC address

SChar8 EthernetPacketPrepare(UChar8 Buff[], UInt16 BufLen, UInt16* Offset, UInt16 * wroteCount) {

    //D8-80-39-BE-04-43 Source MAC Address
    //C8-F7-33-F3-19-E3 Destination MAC Address

    UInt16 tlen = EthTypeLen; //0x0800; //IPv4

    Buff[(*Offset)++] = (UChar8) (EthDestinationMAC);
    Buff[(*Offset)++] = (UChar8) (EthDestinationMAC >> 8);
    Buff[(*Offset)++] = (UChar8) (EthDestinationMAC >> 16);
    Buff[(*Offset)++] = (UChar8) (EthDestinationMAC >> 24);
    Buff[(*Offset)++] = (UChar8) (EthDestinationMAC >> 32);
    Buff[(*Offset)++] = (UChar8) (EthDestinationMAC >> 40);

    //    PC_Debug(0x0D0A, (UInt16*) "Ethernet Layer Src to buffer");
    Buff[(*Offset)++] = (UChar8) (EthMyMAC);
    Buff[(*Offset)++] = (UChar8) (EthMyMAC >> 8);
    Buff[(*Offset)++] = (UChar8) (EthMyMAC >> 16);
    Buff[(*Offset)++] = (UChar8) (EthMyMAC >> 24);
    Buff[(*Offset)++] = (UChar8) (EthMyMAC >> 32);
    Buff[(*Offset)++] = (UChar8) (EthMyMAC >> 40);

    //    PC_Debug(0x0D0A, (UInt16*) "Ethernet Layer TypeLen to buffer");
    Buff[(*Offset)++] = (UChar8) (tlen >> 8);
    Buff[(*Offset)++] = (UChar8) tlen;

    *wroteCount = BufLen + 14;
    //    PC_Debug(*wroteCount, (UInt16*) "Ethernet Buffer ..........");
    //    PC_Debug_Buffer((UChar8*) Buff, *wroteCount+*Offset);
    return 0; //len of packet

}

SChar8 EthernetTranslatePacket(UChar8* buf, UInt16 BufLen) {

    if (BufLen < 14)return -1;
    UInt16 mac1 = (UInt16) buf[0] << 8 | buf[1];
    PC_Debug(mac1, (UInt16*) "\t\t\tDestMac1 ");
    UInt16 mac2 = (UInt16) buf[2] << 8 | buf[3];
    PC_Debug(mac2, (UInt16*) "\t\t\tDestMac2 ");
    UInt16 mac3 = (UInt16) buf[4] << 8 | buf[5];
    PC_Debug(mac3, (UInt16*) "\t\t\tDestMac3 ");
    EthDestinationMAC = ((UInt64) mac3) << 32 | ((UInt32) mac2) << 16 | mac1;

    UInt16 desmac1 = (UInt16) buf[7] << 8 | buf[6];
    PC_Debug(desmac1, (UInt16*) "\t\t\tSourceMac1 ");
    UInt16 desmac2 = (UInt16) buf[9] << 8 | buf[8];
    PC_Debug(desmac2, (UInt16*) "\t\t\tSourceMac2 ");
    UInt16 desmac3 = (UInt16) buf[11] << 8 | buf[10];
    PC_Debug(desmac3, (UInt16*) "\t\t\tSourceMac3 ");
    EthSourceMAC = ((UInt64) desmac3) << 32 | ((UInt32) desmac2) << 16 | desmac1;

    EthTypeLen = (UInt16) buf[12] << 8 | buf[13];
    PC_Debug(EthTypeLen, (UInt16*) "\t\t\tTypeLen ");
    switch (EthTypeLen) {
        case 0x0806:
            PC_Debug(0x0D0A, (UInt16*) "\t\t\t\tARP Packet");
            break;
        case 0x0800:
            PC_Debug(0x0D0A, (UInt16*) "\t\t\t\tIPv4 Packet");
            break;
        case 0x86DD:
            PC_Debug(0x0D0A, (UInt16*) "\t\t\t\tIPv6 Packet");
            break;
        default:
            PC_Debug(0x0D0A, (UInt16*) "\t\t\t\tUnknown Packet type for device");
            break;

    }

    return 0;


}