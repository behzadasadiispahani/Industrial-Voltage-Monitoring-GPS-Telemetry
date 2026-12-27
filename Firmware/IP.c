#include "IP.h"

//UChar8 DestinationAddress[4] = {192, 168, 1, 63}; // Destination IP address
//UInt32 SourceAddressIP = 0xC0A8013D; //192.168.1.61
//UInt32 DestinationAddressIP = 0xC0A8013E; //192.168.1.62

SChar8 IPPacketPrepare(UChar8 Buff[], UInt16 BufLen, UInt16* Offset, UInt16 * wroteCount) {
    /*
            IP: ID = 0x0; Proto = UDP; Len: 328
            IP: Version = 4 (0x4)
            IP: Header Length = 20 (0x14)
            IP: Service Type = 0 (0x0)
            IP: Precedence = Routine
            IP: ...0.... = Normal Delay
            IP: ....0... = Normal Throughput
            IP: .....0.. = Normal Reliability
            IP: Total Length = 328 (0x148)
            IP: Identification = 0 (0x0)
            IP: Flags Summary = 0 (0x0)
            IP: .......0 = Last fragment in datagram
            IP: ......0. = May fragment datagram if necessary
            IP: Fragment Offset = 0 (0x0) bytes
            IP: Time to Live = 128 (0x80)
            IP: Protocol = UDP - User Datagram
            IP: Checksum = 0x39A6
            IP: Source Address = 0.0.0.0
            IP: Destination Address = 255.255.255.255
            IP: Data: Number of data bytes remaining = 308 (0x0134)

     */
    IP_HEADER header;
    UInt16 _Identifier = IPIdentifier;

    header.VersionIHL = 0x40 | 0x05;
    header.TypeOfService = 0;
    header.TotalLength = sizeof (header) + BufLen; //0x0148;
    IPSwap16(&header.TotalLength);

    header.Identification = _Identifier;
    IPSwap16(&header.Identification);
    header.FragmentInfo = 0; //0x4000;
    IPSwap16(&header.FragmentInfo);
    header.TimeToLive = 0x80; //128 sec //0x64 ; //100;    //seconds

    //https://en.wikipedia.org/wiki/List_of_IP_protocol_numbers
    header.Protocol = 0x11; //IPProtocol;  // 0x11 == UDP
    header.HeaderChecksum = 0x0000; //0x39A6;
    header.SourceAddress = IPSourceIP;
    IPSwap32(&header.SourceAddress);
    header.DestAddress = IPDestinationIP;
    IPSwap32(&header.DestAddress);

    UInt16 crc = 0;

#ifdef ENC_DEBUG
    PC_Debug(0x0D0A, (UInt16*) "IP Layer CRC Check");
#endif

    IPCalcChecksum((UChar8*) & header, sizeof (header), &crc);
    header.HeaderChecksum = crc;
    IPSwap16(&header.HeaderChecksum);

    UChar8* ptrHeader = (UChar8*) & header;

    UInt16 i = 0, len = sizeof (header);
    //    PC_Debug(len, (UInt16*) "IP packet len");
    //    PC_Debug(*Offset, (UInt16*) "IP packet offset ");
    for (i = 0; i < len; i++) {
        Buff[(*Offset)++] = *ptrHeader;
        ptrHeader++;
    }
    //    IPSwap16(&header.TotalLength);
    //    *wroteCount = header.TotalLength;
    *wroteCount = sizeof (header) + BufLen;

    //    PC_Debug(*wroteCount, (UInt16*) "IP Buffer ..........");
    //    PC_Debug_Buffer((UChar8*) Buff, *wroteCount+*Offset);
    return 0;
}

SChar8 IPCalcChecksum(UChar8* buffer, UInt16 count, UInt16* crc) {
    UInt16 i;
    UInt16 *pointer;
    UInt16 tmp = 0;
    UInt32 sum;

    i = count >> 1; // 1/2 count
    pointer = (UInt16*) buffer;

    // Calculate the sum of all u16s
    sum = 0x00000000ul;
    while (i--) {
        tmp = *pointer++;
        IPSwap16(&tmp);
        //        PC_Debug(tmp, (UInt16*) "buffer: ");
        sum += tmp;
    }

#ifdef ENC_DEBUG
    PC_Debug(sum, (UInt16*) "CRC sum is ");
#endif
    // Add in the sum of the remaining u8, if present
    //    if (count & 0x1)
    //        dw += (UInt16)*(UChar8*) pointer;
    while (sum & 0xFFFF0000)
        sum = (sum & 0x0000FFFF) + (sum >> 16);

#ifdef ENC_DEBUG
    PC_Debug(sum, (UInt16*) "CRC sum carry is ");
#endif
    // Do an end-around carry (one's complement arrithmatic)
    //    sum = (UInt16) w[0] + (UInt16) w[1];

    // Do another end-around carry in case if the prior add
    // caused a carry out
    //    w[0] += w[1];

    // Return the resulting checksum
    *crc = (UInt16) ~sum;

#ifdef ENC_DEBUG
    PC_Debug(*crc, (UInt16*) "CRC is ");
#endif
    return 0;
}

SChar8 IPSwap16(UInt16* Value) {
    UChar8 H = (UChar8) (*Value >> 8);
    UChar8 L = (UChar8) ((*Value << 8) >> 8);
    *Value = (((UInt16) L) << 8) | H;
    //    *Value = ((UInt16) ((UChar8) * Value) << 8) | (*Value >> 8);
    return 0;
}

SChar8 IPSwap32(UInt32* Value) {
    UInt16 H = (UInt16) (*Value >> 16);
    UInt16 L = (UInt16) ((*Value << 16) >> 16);
    IPSwap16(&H);
    IPSwap16(&L);
    *Value = (((UInt32) L) << 16) | H;
    return 0;
}

SChar8 IPSwap64(UInt64* Value) {
    UInt32 H = (UInt32) (*Value >> 32);
    UInt32 L = (UInt32) ((*Value << 32) >> 32);
    IPSwap32(&H);
    IPSwap32(&L);
    *Value = (((UInt64) L) << 32) | H;
    return 0;
}

SChar8 IPTranslatePacket(UChar8* buf, UInt16 BufLen) {
    if (BufLen < sizeof (IP_HEADER))return -1;

    IP_HEADER ip;

    if (EthTypeLen == 0x0800) {
        ip.VersionIHL = (buf[0] & 0xF0) >> 4;
        PC_Debug(ip.VersionIHL, (UInt16*) "\t\t\tIPv");
        UChar8 IPlen = (buf[0] & 0x0F) * 4;
        PC_Debug(IPlen, (UInt16*) "\t\t\tIPLen");
        ip.Identification = ((UInt16) buf[4]) << 8 | buf[5];
        PC_Debug(ip.Identification, (UInt16*) "\t\t\tIP ID");

        IPProtocol = buf[9];
        PC_Debug(IPProtocol, (UInt16*) "\t\t\tIP Protocol ");

        UInt16 IP1 = ((UInt16) buf[12]) << 8 | buf[13];
        PC_Debug(IP1, (UInt16*) "\t\t\tSource IP1 ");
        UInt16 IP2 = ((UInt16) buf[14]) << 8 | buf[15];
        PC_Debug(IP2, (UInt16*) "\t\t\tSource IP2 ");
        IPDestinationIP = ((UInt32) IP1 << 16) | IP2;
        //    DestinationIPAddress = ((UInt32) (((UInt16) buf[12]) << 8 | buf[13]) << 16) | (((UInt16) buf[14]) << 8 | buf[15]);

        IP1 = ((UInt16) buf[16]) << 8 | buf[17];
        PC_Debug(IP1, (UInt16*) "\t\t\tDest IP1 ");
        IP2 = ((UInt16) buf[18]) << 8 | buf[19];
        PC_Debug(IP2, (UInt16*) "\t\t\tDest IP2 ");
        IPSourceIP = ((UInt32) IP1 << 16) | IP2;
        //    ip.SourceAddress = ((UInt32) (((UInt16) buf[16]) << 8 | buf[17]) << 16) | (((UInt16) buf[18]) << 8 | buf[19]);
    }

    return 0;
}








