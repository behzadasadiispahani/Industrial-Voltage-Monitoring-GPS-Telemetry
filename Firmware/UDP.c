#include "UDP.h"

SChar8 UDPPacketPrepare(UChar8 Buff[], UInt16 BufLen, UInt16* Offset, UInt16 * wroteCount) {

    UDP_HEADER header;

    header.SourcePort = UDPSourcePort;
    IPSwap16(&header.SourcePort);
    header.DestinationPort = UDPDestinationPort;
    IPSwap16(&header.DestinationPort);
    header.Len = sizeof (header) + BufLen;
    IPSwap16(&header.Len);
    header.CheckSum = 0; //for IPv4 can be zero
    //    UInt16 crc = 0;
    //    UDPCalcChecksum(&Buff[(*Offset)], header.Len, &crc);
    //    header.CheckSum = crc;

    //    (UInt16*) & Buff[(*Offset)];
    //    PC_Debug(0x0D0A, (UInt16*) "UDP Layer CRC Check");
    //    IPCalcChecksum(Buff, sizeof (header) + BufLen, &crc);
    //    IPSwap16(&header.CheckSum);


    UChar8* ptrHeader = (UChar8*) & header;

    UInt16 i = 0, len = sizeof (header);
    //    PC_Debug(len, (UInt16*) "UDP packet len");
    //    PC_Debug(*Offset, (UInt16*) "UDP packet offset ");
    for (i = 0; i < len; i++) {
        Buff[(*Offset)++] = *ptrHeader;
        ptrHeader++;
    }
    //    IPSwap16(&header.Len);
    //    *wroteCount = header.Len;
    *wroteCount = sizeof (header) + BufLen;

    //    PC_Debug( sizeof (header) + BufLen , (UInt16*) "UDP Buffer ..........");
    //    PC_Debug_Buffer((UChar8*) Buff, sizeof (header) + BufLen + *Offset);

    return 0;
}

SChar8 UDPTranslatePacket(UChar8* buf, UInt16 BufLen) {
    if (BufLen < sizeof (UDP_HEADER))return -1;

    if (IPProtocol == 0x11) {
        UDPDestinationPort = ((UInt16) buf[0]) << 8 | buf[1];
        PC_Debug(UDPDestinationPort, (UInt16*) "\t\t\tUDP Source port"); //?????? CHECK
        UDPSourcePort = ((UInt16) buf[2]) << 8 | buf[3];
        PC_Debug(UDPSourcePort, (UInt16*) "\t\t\tUDP Destination port");

    }
    return 0;
}
//
//SChar8 UDPCalcChecksum(UChar8* buffer, UInt16 count, UInt16* crc) {
//    UInt32 Checksum = 0;
//    UInt16 tm1 = 0;
//    UInt32 tm2 = IPSourceIP;
//    UInt32 tm3 = IPDestinationIP;
//    UInt16 *DataPtr = (UInt16*) buffer;
//
//    Checksum += 0x11; //protocol
//    PC_Debug((UInt16) Checksum, (UInt16*) "\t\t\t 0x11 crc ");
//
//    IPSwap32(&tm2);
//    Checksum += tm2 >> 16;
//    while ((Checksum & 0xFFFF0000) != 0) {
//        tm1 = (Checksum & 0xFFFF0000) >> 16;
//        Checksum = (Checksum & 0x0000FFFF) + tm1;
//    }
//    PC_Debug((UInt16) Checksum, (UInt16*) "\t\t\t SIP1 crc ");
//
//    Checksum += (UInt16) tm2;
//    while ((Checksum & 0xFFFF0000) != 0) {
//        tm1 = (Checksum & 0xFFFF0000) >> 16;
//        Checksum = (Checksum & 0x0000FFFF) + tm1;
//    }
//    PC_Debug((UInt16) Checksum, (UInt16*) "\t\t\t SIP2 crc ");
//
//    IPSwap32(&tm3);
//    Checksum += tm3 >> 16;
//    while ((Checksum & 0xFFFF0000) != 0) {
//        tm1 = (Checksum & 0xFFFF0000) >> 16;
//        Checksum = (Checksum & 0x0000FFFF) + tm1;
//    }
//    PC_Debug((UInt16) Checksum, (UInt16*) "\t\t\t DIP1 crc ");
//
//    Checksum += (UInt16) tm3;
//    while ((Checksum & 0xFFFF0000) != 0) {
//        tm1 = (Checksum & 0xFFFF0000) >> 16;
//        Checksum = (Checksum & 0x0000FFFF) + tm1;
//    }
//    PC_Debug((UInt16) Checksum, (UInt16*) "\t\t\t DIP2 crc ");
//
//    while (count) {
//        tm1 = *DataPtr++;
//        IPSwap16(&tm1);
//        Checksum += tm1;
//        while ((Checksum & 0xFFFF0000) != 0) {
//            tm1 = (Checksum & 0xFFFF0000) >> 16;
//            Checksum = (Checksum & 0x0000FFFF) + tm1;
//        }
//        PC_Debug((UInt16) Checksum, (UInt16*) "\t\t\t WW crc ");
//        count -= 2;
//    }
//    *crc = (UInt16) Checksum;
//    PC_Debug(*crc, (UInt16*) "\t\t\t CRC ");
//    return 0;
//}
//

//UInt16 checksum(UChar8 *buf, UInt16 nbytes, UInt16 sum) {
//    UInt16 i;
//
//    /* Checksum all the pairs of bytes first... */
//    for (i = 0; i < (nbytes & ~1U); i += 2) {
//        sum += (UInt16) (*((UInt16 *) (buf + i)));
//        if (sum > 0xFFFF)
//            sum -= 0xFFFF;
//    }
//
//    /*
//     * If there's a single byte left over, checksum it, too.
//     * Network byte order is big-endian, so the remaining byte is
//     * the high byte.
//     */
//    if (i < nbytes) {
//        sum += buf[i] << 8;
//        if (sum > 0xFFFF)
//            sum -= 0xFFFF;
//    }
//
//    return (sum);
//}
//
//
