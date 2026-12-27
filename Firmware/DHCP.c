

//TODO: Lease IP . اجاره کردن آی پی . و بررسی تمدید کردن آن برای مدت زمان بیشتر



#include "DHCP.h"

//Char8 DHCPClientInitializedOnce = false;

SChar8 DHCPARPReq(UChar8 Buff[], UInt16 BufLen, UInt16* Offset, UInt16 * wroteCount) {

    Buff[(*Offset)++] = 0x00; //Ethernet (HTYPE)
    Buff[(*Offset)++] = 0x01;

    Buff[(*Offset)++] = 0x08; //IPv4 (PTYPE)
    Buff[(*Offset)++] = 0x00;

    Buff[(*Offset)++] = 0x06; //HLEN
    Buff[(*Offset)++] = 0x04; //PLEN

    Buff[(*Offset)++] = 0x00; //OPER
    Buff[(*Offset)++] = 0x01;

    Buff[(*Offset)++] = (UChar8) (EthMyMAC); //SHA
    Buff[(*Offset)++] = (UChar8) (EthMyMAC >> 8);
    Buff[(*Offset)++] = (UChar8) (EthMyMAC >> 16);
    Buff[(*Offset)++] = (UChar8) (EthMyMAC >> 24);
    Buff[(*Offset)++] = (UChar8) (EthMyMAC >> 32);
    Buff[(*Offset)++] = (UChar8) (EthMyMAC >> 40);

    Buff[(*Offset)++] = (UChar8) (IPSourceIP >> 24); //SPA
    Buff[(*Offset)++] = (UChar8) (IPSourceIP >> 16); //SPA
    Buff[(*Offset)++] = (UChar8) (IPSourceIP >> 8); //SPA
    Buff[(*Offset)++] = (UChar8) (IPSourceIP); //SPA

    Buff[(*Offset)++] = (UChar8) (EthDestinationMAC); //
    Buff[(*Offset)++] = (UChar8) (EthDestinationMAC >> 8);
    Buff[(*Offset)++] = (UChar8) (EthDestinationMAC >> 16);
    Buff[(*Offset)++] = (UChar8) (EthDestinationMAC >> 24);
    Buff[(*Offset)++] = (UChar8) (EthDestinationMAC >> 32);
    Buff[(*Offset)++] = (UChar8) (EthDestinationMAC >> 40);

    Buff[(*Offset)++] = (UChar8) (IPDestinationIP >> 24); //1
    Buff[(*Offset)++] = (UChar8) (IPDestinationIP >> 16); //1
    Buff[(*Offset)++] = (UChar8) (IPDestinationIP >> 8); //168
    Buff[(*Offset)++] = (UChar8) (IPDestinationIP); //192
    //
    //    Buff[(*Offset)++] = 0;
    //    Buff[(*Offset)++] = 0;
    //    Buff[(*Offset)++] = 0;
    //    Buff[(*Offset)++] = 0;
    //    Buff[(*Offset)++] = 0;
    //    Buff[(*Offset)++] = 0;
    //    Buff[(*Offset)++] = 0;
    //    Buff[(*Offset)++] = 0;
    //    Buff[(*Offset)++] = 0;
    //    Buff[(*Offset)++] = 0;
    //    Buff[(*Offset)++] = 0;
    //    Buff[(*Offset)++] = 0;
    //    Buff[(*Offset)++] = 0;
    //    Buff[(*Offset)++] = 0;
    //    Buff[(*Offset)++] = 0;
    //    Buff[(*Offset)++] = 0;
    //    Buff[(*Offset)++] = 0;
    //    Buff[(*Offset)++] = 0;

    *wroteCount = 28;
    return 0;
}

SChar8 DHCPARPResp(UChar8 Buff[], UInt16 BufLen, UInt16* Offset, UInt16 * wroteCount) {

    Buff[(*Offset)++] = 0x00; //Ethernet (HTYPE)
    Buff[(*Offset)++] = 0x01;

    Buff[(*Offset)++] = 0x08; //IPv4 (PTYPE)
    Buff[(*Offset)++] = 0x00;

    Buff[(*Offset)++] = 0x06; //HLEN
    Buff[(*Offset)++] = 0x04; //PLEN

    Buff[(*Offset)++] = 0x00; //OPER
    Buff[(*Offset)++] = 0x02;

    Buff[(*Offset)++] = (UChar8) (EthMyMAC); //SHA
    Buff[(*Offset)++] = (UChar8) (EthMyMAC >> 8);
    Buff[(*Offset)++] = (UChar8) (EthMyMAC >> 16);
    Buff[(*Offset)++] = (UChar8) (EthMyMAC >> 24);
    Buff[(*Offset)++] = (UChar8) (EthMyMAC >> 32);
    Buff[(*Offset)++] = (UChar8) (EthMyMAC >> 40);

    Buff[(*Offset)++] = (UChar8) (IPMyIP >> 24); //SPA
    Buff[(*Offset)++] = (UChar8) (IPMyIP >> 16); //SPA
    Buff[(*Offset)++] = (UChar8) (IPMyIP >> 8); //SPA
    Buff[(*Offset)++] = (UChar8) (IPMyIP); //SPA

    Buff[(*Offset)++] = (UChar8) (EthDestinationMAC);
    Buff[(*Offset)++] = (UChar8) (EthDestinationMAC >> 8);
    Buff[(*Offset)++] = (UChar8) (EthDestinationMAC >> 16);
    Buff[(*Offset)++] = (UChar8) (EthDestinationMAC >> 24);
    Buff[(*Offset)++] = (UChar8) (EthDestinationMAC >> 32);
    Buff[(*Offset)++] = (UChar8) (EthDestinationMAC >> 40);

    Buff[(*Offset)++] = (UChar8) (IPDestinationIP >> 24);
    Buff[(*Offset)++] = (UChar8) (IPDestinationIP >> 16);
    Buff[(*Offset)++] = (UChar8) (IPDestinationIP >> 8);
    Buff[(*Offset)++] = (UChar8) (IPDestinationIP);

    //    Buff[(*Offset)++] = 0;
    //    Buff[(*Offset)++] = 0;
    //    Buff[(*Offset)++] = 0;
    //    Buff[(*Offset)++] = 0;
    //    Buff[(*Offset)++] = 0;
    //    Buff[(*Offset)++] = 0;
    //    Buff[(*Offset)++] = 0;
    //    Buff[(*Offset)++] = 0;
    //    Buff[(*Offset)++] = 0;
    //    Buff[(*Offset)++] = 0;
    //    Buff[(*Offset)++] = 0;
    //    Buff[(*Offset)++] = 0;
    //    Buff[(*Offset)++] = 0;
    //    Buff[(*Offset)++] = 0;
    //    Buff[(*Offset)++] = 0;
    //    Buff[(*Offset)++] = 0;
    //    Buff[(*Offset)++] = 0;
    //    Buff[(*Offset)++] = 0;

    *wroteCount = 28;
    return 0;
}

SChar8 DHCPDiscover(UChar8 Buff[], UInt16 BufLen, UInt16* Offset, UInt16 * wroteCount) {

    /*
                DHCP: Discover           (xid=21274A1D)
                DHCP: Op Code           (op)     = 1 (0x1)
                DHCP: Hardware Type     (htype)  = 1 (0x1) 10Mb Ethernet
                DHCP: Hardware Address Length (hlen) = 6 (0x6)
                DHCP: Hops              (hops)   = 0 (0x0)
                DHCP: Transaction ID    (xid)    = 556223005 (0x21274A1D)
                DHCP: Seconds           (secs)   = 0 (0x0)
                DHCP: Flags             (flags)  = 0 (0x0)
                DHCP: 0............... = No Broadcast
                DHCP: Client IP Address (ciaddr) = 0.0.0.0
                DHCP: Your   IP Address (yiaddr) = 0.0.0.0
                DHCP: Server IP Address (siaddr) = 0.0.0.0
                DHCP: Relay  IP Address (giaddr) = 0.0.0.0
                DHCP: Client Ethernet Address (chaddr) = 08002B2ED85E
                DHCP: Server Host Name  (sname)  = <Blank>
                DHCP: Boot File Name    (file)   = <Blank>
                DHCP: Magic Cookie = [OK]
                DHCP: Option Field      (options)
                DHCP: DHCP Message Type      = DHCP Discover
                DHCP: Client-identifier      = (Type: 1) 08 00 2b 2e d8 5e
                DHCP: Host Name              = JUMBO-WS
                DHCP: Parameter Request List = (Length: 7) 01 0f 03 2c 2e 2f 06
                DHCP: End of this option field

     */
    DHCP_HEADER discRequest;
    discRequest.OP = DHCP_OP_REQ_MES;
    discRequest. HTYPE = DHCP_HTYPE_ETHERNET; //medium used is ethernet
    discRequest. HLEN = 0x06; //because an ethernet address (MAC address) is 6 octets long
    discRequest. HOPS = 0x00;
    discRequest. XID = DHCP_XID;
    IPSwap32(&discRequest. XID);
    discRequest. SECS = 0;
    IPSwap16(&discRequest. SECS);
    discRequest. FLAGS = 0;
    IPSwap16(&discRequest. FLAGS);
    discRequest. CIADDR = DHCP_ClientIP; //Client IP Address
    //    IPSwap32(&discRequest. CIADDR);
    discRequest. YIADDR = DHCP_YourIP; //Your IP Address
    //    IPSwap32(&discRequest. YIADDR);
    discRequest. SIADDR = DHCP_ServerIP; //0xFFFFFFFF; //Server IP Address
    IPSwap32(&discRequest. SIADDR);
    discRequest. GIADDR = DHCP_GatewayIP; //Gateway IP Address
    IPSwap32(&discRequest. GIADDR);
    //TODO: swap MACAddress
    //    IPSwap64(&MACAddress);
    discRequest. CHIADDR1 = EthMyMAC; //0xD88039BE0443; //Client Hardware Address       //MAC Address
    discRequest. CHIADDR2 = EthMyMAC >> 32; //Client Hardware Address       //MAC Address
    discRequest. CHIADDR3 = 0; //Client Hardware Address       //MAC Address
    //    IPSwap32(&discRequest. CHIADDR3);
    discRequest. CHIADDR4 = 0; //Client Hardware Address       //MAC Address
    //    IPSwap32(&discRequest. CHIADDR4);

    //192 byte of 0000
    memset(&discRequest. ServerHostName, '\0', 64);

    memset(&discRequest. Filename, '\0', 128);
    //
    discRequest. Magic = DHCP_MAGIC; //DHCP
    IPSwap32(&discRequest. Magic);
    discRequest. Options[0] = 53; //DHCP Type   0x35
    discRequest. Options[1] = 1; //len
    discRequest. Options[2] = 3; //discover

    discRequest. Options[3] = 61; //client Identifier   0x3D
    discRequest. Options[4] = 7; //len
    discRequest. Options[5] = 0x01; //ethernet

    discRequest. Options[6] = (UChar8) (EthMyMAC); //mac
    discRequest. Options[7] = (UChar8) (EthMyMAC >> 8); //mac
    discRequest. Options[8] = (UChar8) (EthMyMAC >> 16); //mac
    discRequest. Options[9] = (UChar8) (EthMyMAC >> 24); //mac
    discRequest. Options[10] = (UChar8) (EthMyMAC >> 32); //mac
    discRequest. Options[11] = (UChar8) (EthMyMAC >> 40); //mac

    discRequest. Options[12] = 50; //IP Requested   0x32
    discRequest. Options[13] = 4; //len
    discRequest. Options[14] = 192; //
    discRequest. Options[15] = 168; //
    discRequest. Options[16] = 1; //
    discRequest. Options[17] = 65; //

    discRequest. Options[18] = 12; //
    discRequest. Options[19] = 3; //
    discRequest. Options[20] = 'B'; //
    discRequest. Options[21] = 'A'; //
    discRequest. Options[22] = 'I'; //
    //    discRequest. Options[23] = '.'; //
    //    discRequest. Options[24] = 'I'; //

    discRequest. Options[23] = 81;
    discRequest. Options[24] = 6;
    discRequest. Options[25] = 0;
    discRequest. Options[26] = 0;
    discRequest. Options[27] = 0;
    discRequest. Options[28] = 'B';
    discRequest. Options[29] = 'A';
    discRequest. Options[30] = 'I';

    discRequest. Options[31] = 60;
    discRequest. Options[32] = 8;
    discRequest. Options[33] = 'M';
    discRequest. Options[34] = 'S';
    discRequest. Options[35] = 'F';
    discRequest. Options[36] = 'T';
    discRequest. Options[37] = ' ';
    discRequest. Options[38] = '5';
    discRequest. Options[39] = '.';
    discRequest. Options[40] = '0';

    discRequest. Options[41] = 55; //Params requested List  0x37
    discRequest. Options[42] = 13; //len
    discRequest. Options[43] = 1; //Subnet Mask
    discRequest. Options[44] = 15; //Domain Name
    discRequest. Options[45] = 3; //Router
    discRequest. Options[46] = 6; //Domain Name Server
    discRequest. Options[47] = 44;
    discRequest. Options[48] = 46;
    discRequest. Options[49] = 47;
    discRequest. Options[50] = 31;
    discRequest. Options[51] = 33;
    discRequest. Options[52] = 121;
    discRequest. Options[53] = 249;
    discRequest. Options[54] = 252;
    discRequest. Options[55] = 43;
    discRequest. Options[56] = 0xFF;
    discRequest. Options[57] = 0;
    discRequest. Options[58] = 0;
    discRequest. Options[59] = 0;


    //OPcode option = 12
    //    const Char8* myHostName = "Behzad+989356444348Isfahani";
    // UInt16 myhostnameLen=strlen(myHostName);
    //    memcpy(&discRequest. Options[], myHostName,myhostnameLen);


    //    memset(&discRequest. Options[32], '\0', 60 - 32);

    UChar8* ptrHeader = (UChar8*) & discRequest;

    UInt16 i = 0, len = sizeof (discRequest); //+ *Offset;

    //    PC_Debug(len, (UInt16*) "DHCP packet len");
    //    PC_Debug(*Offset, (UInt16*) "DHCP packet offset ");
    for (i = 0; i < len; i++) {
        Buff[(*Offset)++] = *ptrHeader;
        ptrHeader++;
    }
    *wroteCount = len;
    //    PC_Debug(len, (UInt16*) "DHCP Discover Buffer ..........");
    //    PC_Debug_Buffer((UChar8*) Buff, len + *Offset);

    return 0;

}

SChar8 DHCPRequest(UChar8 Buff[], UInt16 BufLen, UInt16* Offset, UInt16 * wroteCount) {

    /*
                DHCP: Request           (xid=21274A1D)
                DHCP: Op Code           (op)     = 1 (0x1)
                DHCP: Hardware Type     (htype)  = 1 (0x1) 10Mb Ethernet
                DHCP: Hardware Address Length (hlen) = 6 (0x6)
                DHCP: Hops              (hops)   = 0 (0x0)
                DHCP: Transaction ID    (xid)    = 556223005 (0x21274A1D)
                DHCP: Seconds           (secs)   = 0 (0x0)
                DHCP: Flags             (flags)  = 0 (0x0)
                DHCP: 0............... = No Broadcast
                DHCP: Client IP Address (ciaddr) = 0.0.0.0
                DHCP: Your   IP Address (yiaddr) = 0.0.0.0
                DHCP: Server IP Address (siaddr) = 0.0.0.0
                DHCP: Relay  IP Address (giaddr) = 0.0.0.0
                DHCP: Client Ethernet Address (chaddr) = 08002B2ED85E
                DHCP: Server Host Name  (sname)  = <Blank>
                DHCP: Boot File Name    (file)   = <Blank>
                DHCP: Magic Cookie = [OK]
                DHCP: Option Field      (options)
                DHCP: DHCP Message Type      = DHCP Discover
                DHCP: Client-identifier      = (Type: 1) 08 00 2b 2e d8 5e
                DHCP: Host Name              = JUMBO-WS
                DHCP: Parameter Request List = (Length: 7) 01 0f 03 2c 2e 2f 06
                DHCP: End of this option field

     */
    DHCP_HEADER discRequest;
    discRequest.OP = DHCP_OP_REQ_MES;
    discRequest. HTYPE = DHCP_HTYPE_ETHERNET; //medium used is ethernet
    discRequest. HLEN = 0x06; //because an ethernet address (MAC address) is 6 octets long
    discRequest. HOPS = 0x00;
    discRequest. XID = DHCP_XID;
    IPSwap32(&discRequest. XID);
    discRequest. SECS = 2;
    IPSwap16(&discRequest. SECS);
    discRequest. FLAGS = 0;
    IPSwap16(&discRequest. FLAGS);
    discRequest. CIADDR = DHCP_ClientIP; //Client IP Address
    //    IPSwap32(&discRequest. CIADDR);
    discRequest. YIADDR = DHCP_YourIP; //Your IP Address
    //    IPSwap32(&discRequest. YIADDR);
    discRequest. SIADDR = DHCP_ServerIP; //0xFFFFFFFF; //Server IP Address
    IPSwap32(&discRequest. SIADDR);
    discRequest. GIADDR = DHCP_GatewayIP; //Gateway IP Address
    IPSwap32(&discRequest. GIADDR);
    //TODO: swap MACAddress
    //    IPSwap64(&MACAddress);
    discRequest. CHIADDR1 = EthMyMAC; //0xD88039BE0443; //Client Hardware Address       //MAC Address
    discRequest. CHIADDR2 = EthMyMAC >> 32; //Client Hardware Address       //MAC Address
    discRequest. CHIADDR3 = 0; //Client Hardware Address       //MAC Address
    //    IPSwap32(&discRequest. CHIADDR3);
    discRequest. CHIADDR4 = 0; //Client Hardware Address       //MAC Address
    //    IPSwap32(&discRequest. CHIADDR4);

    //192 byte of 0000
    memset(&discRequest. ServerHostName, '\0', 64);

    memset(&discRequest. Filename, '\0', 128);
    //
    discRequest. Magic = DHCP_MAGIC; //DHCP
    IPSwap32(&discRequest. Magic);
    discRequest. Options[0] = 53; //DHCP Type   0x35
    discRequest. Options[1] = 1; //len
    discRequest. Options[2] = 3; //discover

    discRequest. Options[3] = 50; //IP Requested   0x32
    discRequest. Options[4] = 4; //len
    discRequest. Options[5] = 192; //
    discRequest. Options[6] = 168; //
    discRequest. Options[7] = 1; //
    discRequest. Options[8] = 65; //

    discRequest. Options[9] = 54; //DHCP Sever IP
    discRequest. Options[10] = 4; //len
    discRequest. Options[11] = (UChar8) (DHCP_ServerIP);
    discRequest. Options[12] = (UChar8) (DHCP_ServerIP >> 8);
    discRequest. Options[13] = (UChar8) (DHCP_ServerIP >> 16);
    discRequest. Options[14] = (UChar8) (DHCP_ServerIP >> 24);

    discRequest. Options[15] = 0xFF; //End
    memset(&discRequest. Options[16], '\0', 64 - 16);

    UChar8* ptrHeader = (UChar8*) & discRequest;

    UInt16 i = 0, len = sizeof (discRequest); //+ *Offset;

    //    PC_Debug(len, (UInt16*) "DHCP packet len");
    //    PC_Debug(*Offset, (UInt16*) "DHCP packet offset ");
    for (i = 0; i < len; i++) {
        Buff[(*Offset)++] = *ptrHeader;
        ptrHeader++;
    }
    *wroteCount = len;
    //    PC_Debug(len, (UInt16*) "DHCP Discover Buffer ..........");
    //    PC_Debug_Buffer((UChar8*) Buff, len + *Offset);

    return 0;

}

SChar8 DHCPTranslatePacket(UChar8* buf, UInt16 BufLen) {
    if (BufLen <sizeof (DHCP_HEADER) - 64)return -1; //sizeof (DHCP_HEADER.Options)

    //    DHCPMagic= ((UInt32) (((UInt16) buf[236]) << 8 | buf[237]) << 16) | (((UInt16) buf[238]) << 8 | buf[239]);
    UInt16 low = ((UInt16) buf[236]) << 8 | buf[237];
    PC_Debug(low, (UInt16*) "\t\t\tMagic 1 ");
    UInt16 high = ((UInt16) buf[238]) << 8 | buf[239];
    PC_Debug(high, (UInt16*) "\t\t\tMgic 2 ");
    DHCP_Magic = ((UInt32) low << 16) | high;
    UInt16 offset = 240;
    UInt16 midd = 0;
    UInt16 i = 0;

    if (DHCP_Magic == DHCP_MAGIC) {
        if (buf[i] == 0x02)
            PC_Debug(buf[i], (UInt16*) "\t\t\tDHCP Boot Reply");
        if (buf[++i] == 0x01)
            PC_Debug(buf[i], (UInt16*) "\t\t\tDHCP Ethernet");
        if (buf[++i] == 0x06)
            PC_Debug(buf[i], (UInt16*) "\t\t\tDHCP Ethernet Len ");

        i++;
        i++;
        low = ((UInt16) buf[i]) << 8 | buf[i + 1];
        i += 2;
        high = ((UInt16) buf[i]) << 8 | buf[i + 1];
        DHCP_XID = ((UInt32) low << 16) | high;

        PC_Debug((UInt16) DHCP_XID, (UInt16*) "\t\t\tTransaction ID ");
        PC_Debug((UInt16) (DHCP_XID >> 16), (UInt16*) "\t\t\tTransaction ID ");

        i += 2;
        low = ((UInt16) buf[i]) << 8 | buf[i + 1];

        PC_Debug(low, (UInt16*) "\t\t\tSec ");

        i += 2;
        low = ((UInt16) buf[i]) << 8 | buf[i + 1];

        PC_Debug(low, (UInt16*) "\t\t\tBootpFlag ");

        i += 2;
        low = ((UInt16) buf[i]) << 8 | buf[i + 1];
        i += 2;
        high = ((UInt16) buf[i]) << 8 | buf[i + 1];
        DHCP_ClientIP = ((UInt32) low << 16) | high;

        PC_Debug(low, (UInt16*) "\t\t\tCIP ");
        PC_Debug(high, (UInt16*) "\t\t\tCIP ");

        i += 2;
        low = ((UInt16) buf[i]) << 8 | buf[i + 1];
        i += 2;
        high = ((UInt16) buf[i]) << 8 | buf[i + 1];
        DHCP_YourIP = ((UInt32) low << 16) | high;

        PC_Debug(low, (UInt16*) "\t\t\tYIP ");
        PC_Debug(high, (UInt16*) "\t\t\tYIP ");

        i += 2;
        low = ((UInt16) buf[i]) << 8 | buf[i + 1];
        i += 2;
        high = ((UInt16) buf[i]) << 8 | buf[i + 1];
        DHCP_ServerIP = ((UInt32) low << 16) | high;

        PC_Debug(low, (UInt16*) "\t\t\tSIP ");
        PC_Debug(high, (UInt16*) "\t\t\tSIP ");

        i += 2;
        low = ((UInt16) buf[i]) << 8 | buf[i + 1];
        i += 2;
        high = ((UInt16) buf[i]) << 8 | buf[i + 1];
        DHCP_GatewayIP = ((UInt32) low << 16) | high;
        PC_Debug(low, (UInt16*) "\t\t\tGIP ");
        PC_Debug(high, (UInt16*) "\t\t\tGIP ");

        i += 2;
        low = ((UInt16) buf[i]) << 8 | buf[i + 1];
        i += 2;
        midd = ((UInt16) buf[i]) << 8 | buf[i + 1];
        i += 2;
        high = ((UInt16) buf[i]) << 8 | buf[i + 1];

        PC_Debug(low, (UInt16*) "\t\t\tMAC ");
        PC_Debug(midd, (UInt16*) "\t\t\tMAC ");
        PC_Debug(high, (UInt16*) "\t\t\tMAC ");

        i += 2;
        PC_Debug(((UInt16) buf[i]) << 8 | buf[i + 1], (UInt16*) "\t\t\tMAC padding ");
        i += 2;
        PC_Debug(((UInt16) buf[i]) << 8 | buf[i + 1], (UInt16*) "\t\t\tMAC padding ");
        i += 2;
        PC_Debug(((UInt16) buf[i]) << 8 | buf[i + 1], (UInt16*) "\t\t\tMAC padding ");
        i += 2;
        PC_Debug(((UInt16) buf[i]) << 8 | buf[i + 1], (UInt16*) "\t\t\tMAC padding ");
        i += 2;
        PC_Debug(((UInt16) buf[i]) << 8 | buf[i + 1], (UInt16*) "\t\t\tMAC padding ");

        i += 2;
        low = ((UInt16) buf[i]) << 8 | buf[i + 1];
        i += 2;
        high = ((UInt16) buf[i]) << 8 | buf[i + 1];
        DHCP_Host = ((UInt64) (((UInt32) low << 16) | high)) << 32;

        PC_Debug(low, (UInt16*) "\t\t\tServer Host Name ");
        PC_Debug(high, (UInt16*) "\t\t\tServer Host Name ");

        i += 2;
        low = ((UInt16) buf[i]) << 8 | buf[i + 1];
        i += 2;
        high = ((UInt16) buf[i]) << 8 | buf[i + 1];
        DHCP_Host |= (((UInt32) low << 16) | high);

        PC_Debug(low, (UInt16*) "\t\t\tServer Host Name ");
        PC_Debug(high, (UInt16*) "\t\t\tServer Host Name ");

        UInt16 IP1 = 0, IP2 = 0;
        offset = 240;
        while (buf[offset] != 0xFF)
            switch (buf[offset]) {
                case 0x35://53 type
                    PC_Debug(buf[offset], (UInt16*) "\t\t\tDHCP Message Type ");
                    offset += 2;
                    DHCP_Last_State = buf[offset];
                    switch (buf[offset]) {
                        case 0x01:
                            PC_Debug(buf[offset], (UInt16*) "\t\t\tDHCP  Discover");
                            break;
                        case 0x02:
                            PC_Debug(buf[offset ], (UInt16*) "\t\t\tDHCP  Offer");
                            break;
                        case 0x03:
                            PC_Debug(buf[offset ], (UInt16*) "\t\t\tDHCP  Request");
                            break;
                        case 0x04:
                            PC_Debug(buf[offset ], (UInt16*) "\t\t\tDHCP  Decline");
                            break;
                        case 0x05:
                            PC_Debug(buf[offset ], (UInt16*) "\t\t\tDHCP  Ack");
                            break;
                        case 0x06:
                            PC_Debug(buf[offset ], (UInt16*) "\t\t\tDHCP  NAck");
                            break;
                        case 0x07:
                            PC_Debug(buf[offset ], (UInt16*) "\t\t\tDHCP  Release");
                            break;
                        case 0x08:
                            PC_Debug(buf[offset ], (UInt16*) "\t\t\tDHCP  Informational");
                            break;
                    }
                    offset += buf[offset - 1];
                    break;

                case 0x01://subnet
                    offset += 2;
                    IP1 = ((UInt16) buf[offset ]) << 8 | buf[offset + 1];
                    PC_Debug(IP1, (UInt16*) "\t\t\tSubnet IP1 ");
                    IP2 = ((UInt16) buf[offset + 2]) << 8 | buf[offset + 3];
                    PC_Debug(IP2, (UInt16*) "\t\t\tSubnet IP2 ");
                    DHCP_SubnetIP = ((UInt32) IP1 << 16) | IP2;
                    offset += buf[offset - 1];

                    break;

                case 0x03://Router
                    offset += 2;
                    IP1 = ((UInt16) buf[offset ]) << 8 | buf[offset + 1];
                    PC_Debug(IP1, (UInt16*) "\t\t\tRouter IP1 ");
                    IP2 = ((UInt16) buf[offset + 2]) << 8 | buf[offset + 3];
                    PC_Debug(IP2, (UInt16*) "\t\t\tRouter IP2 ");
                    DHCP_RouterIP = ((UInt32) IP1 << 16) | IP2;
                    offset += buf[offset - 1];

                    break;
                case 0x06://6 DNS
                    offset += 2;
                    IP1 = ((UInt16) buf[offset ]) << 8 | buf[offset + 1];
                    PC_Debug(IP1, (UInt16*) "\t\t\tDNS IP1 ");
                    IP2 = ((UInt16) buf[offset + 2]) << 8 | buf[offset + 3];
                    PC_Debug(IP2, (UInt16*) "\t\t\tDNS IP2 ");
                    DHCP_DNSIP = ((UInt32) IP1 << 16) | IP2;
                    offset += buf[offset - 1];

                    break;
                case 0x0F://15 Domain Name
                    offset += 2;
                    IP1 = ((UInt16) buf[offset ]) << 8 | buf[offset + 1];
                    PC_Debug(IP1, (UInt16*) "\t\t\tDomain Name "); //TODO: Eshtebahe......
                    IP2 = ((UInt16) buf[offset + 2]) << 8 | buf[offset + 3];
                    PC_Debug(IP2, (UInt16*) "\t\t\tDomain Name ");
                    //                    DHCP_DomainName = ((UInt32) IP1 << 16) | IP2;
                    offset += buf[offset - 1];

                    break;
                    //                case 0x32://50
                    //                    PC_Debug(0x0D0A, (UInt16*) "\t\t\tRequested IP ");
                    //
                    //                    break;

                case 0x33:// IP Lease time
                    offset += 2;
                    IP1 = ((UInt16) buf[offset ]) << 8 | buf[offset + 1];
                    PC_Debug(IP1, (UInt16*) "\t\t\tIP Lease time ");
                    IP2 = ((UInt16) buf[offset + 2]) << 8 | buf[offset + 3];
                    PC_Debug(IP2, (UInt16*) "\t\t\tIP Lease time ");
                    //                    SIADDR = ((UInt32) IP1 << 16) | IP2;
                    offset += buf[offset - 1];

                    break;
                case 0x36:// DHCP Server
                    offset += 2;
                    IP1 = ((UInt16) buf[offset ]) << 8 | buf[offset + 1];
                    PC_Debug(IP1, (UInt16*) "\t\t\tDHCP Server IP ");
                    IP2 = ((UInt16) buf[offset + 2]) << 8 | buf[offset + 3];
                    PC_Debug(IP2, (UInt16*) "\t\t\tDHCP Server IP ");
                    DHCP_ServerIP = ((UInt32) IP1 << 16) | IP2;
                    offset += buf[offset - 1];

                    break;
                case 0x3A:// Renewal time
                    offset += 2;
                    IP1 = ((UInt16) buf[offset ]) << 8 | buf[offset + 1];
                    PC_Debug(IP1, (UInt16*) "\t\t\tReNewall time ");
                    IP2 = ((UInt16) buf[offset + 2]) << 8 | buf[offset + 3];
                    PC_Debug(IP2, (UInt16*) "\t\t\tReNewall time ");
                    //                    SIADDR = ((UInt32) IP1 << 16) | IP2;
                    offset += buf[offset - 1];

                    break;
                case 0x3B:// Rebinding time
                    offset += 2;
                    IP1 = ((UInt16) buf[offset ]) << 8 | buf[offset + 1];
                    PC_Debug(IP1, (UInt16*) "\t\t\tRebinding time ");
                    IP2 = ((UInt16) buf[offset + 2]) << 8 | buf[offset + 3];
                    PC_Debug(IP2, (UInt16*) "\t\t\tRebinding time ");
                    //                    SIADDR = ((UInt32) IP1 << 16) | IP2;
                    offset += buf[offset - 1];

                    break;
                default:
                    PC_Debug(0x0d0a, (UInt16*) "\t\t\tdefault...may be incorrect");
                    offset += buf[offset + 1] + 2;

            }


    }

    return 0;
}


