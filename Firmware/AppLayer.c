#include "AppLayer.h"

volatile UInt16 DHCPPacketStartPointer = 0;
volatile UInt16 ARPReqPacketStartPointer = 0;
volatile UInt16 DHCP_ARPRespPacketStartPointer = 0;

UChar8 SEND_BUFF[SEND_BUFLEN];

UChar8 REC_BUFF[REC_BUFLEN];

UInt16 Len = 0, Len_Stable = 0;
UInt16 DataLen = 216 + 24;

SChar8 AppLayerStart() {

#define EthernetStateREADY         0xFF
#define EthernetStateNOTREADY      0xF0

    UInt16 ret = 0; //, i = 0;
    UInt16 DHCPDiscoverPacketLen = 0;
    UInt16 DHCP_ARPPacketLen = 28 + 14;
    SChar8 rt = 0;

    UInt16 offset = 0;
    UInt16 offset_stable = 0;
    ////////////////////
    UInt16 ltmp = SEND_BUFLEN;
    bufPtr = SEND_BUFF;
    buflenPtr = &ltmp;
    bufoffsetPtr = &offset_stable;
    ////////////////////

    ENC424ResetRXBuffer();
    __delay_ms(3000);

    //    memset(BUFF, '\0', buflen);
    //    AppLayerPreparingReqARPPacket(BUFF, &Len);
    //    ARPPacketLen = Len;
    //    ARPReqPacketStartPointer = NextTxPacketPointer;
    //    rt = AppLayerSendPacket(ARPReqPacketStartPointer, ARPPacketLen, BUFF, &Len, 1); //Send to SRAM and Transmit
    //    __delay_ms(1000);

    DHCP_ARPRespPacketStartPointer = NextTxPacketPointer;
    NextTxPacketPointer += DHCP_ARPPacketLen;

    DHCPPacketStartPointer = NextTxPacketPointer;
    NextTxPacketPointer += 700;
    UInt16 i = 0;

    UInt16 ReceivedBuffLen = REC_BUFLEN;
    UChar8 EthernetState = EthernetStateNOTREADY;
    UChar8 FailOpCount = 0;

    //    memset(SEND_BUFF, '\0', DHCP_ARPPacketLen);
    //    AppLayerPreparingDHCPARPReqPacket(SEND_BUFF, &Len);
    //    PC_Debug(0x0D0A, (UInt16*) "--->>> Transmiting an ARP Packet....");
    //    AppLayerSendPacket(DHCP_ARPRespPacketStartPointer, DHCP_ARPPacketLen, SEND_BUFF, &Len, 1); // Transmit ONLY
    //    AppLayerSendPacket(DHCP_ARPRespPacketStartPointer, DHCP_ARPPacketLen, BUFF, &Len, 0); // Transmit ONLY

    memset(SEND_BUFF, '\0', DHCPDiscoverPacketLen);
    AppLayerPreparingDHCPDiscoverPacket(SEND_BUFF, &Len);
    DHCPDiscoverPacketLen = Len;

    PC_Debug(0x0D0A, (UInt16*) "--->>> Transmiting a DHCP Discover Packet....");
    AppLayerSendPacket(DHCPPacketStartPointer, DHCPDiscoverPacketLen, SEND_BUFF, &Len, 1); // Transmit ONLY
    //    AppLayerSendPacket(DHCPPacketStartPointer, DHCPDiscoverPacketLen, BUFF, &Len, 0); // Transmit ONLY
    EthernetState = EthernetStateNOTREADY;


    UInt16 DATAPacketStartPointer; // = NextTxPacketPointer;
    UInt16 DATAPacketLen; //= DataLen + 14 + 20 + 8;
    //    NextTxPacketPointer += DATAPacketLen + 2;



    while (1) {

        //        if (EthernetState == EthernetStateNOTREADY)
        //            PC_Debug(0x0D0A, (UInt16*) "EthernetState not Ready");
        //        if (EthernetState == EthernetStateREADY)
        //            PC_Debug(0x0D0A, (UInt16*) "EthernetState Ready");
        switch (EthernetState) {
            case EthernetStateNOTREADY:
            {
                offset = 0;
                __delay_us(1);
                while (rt > 0) {
                    rt--;
                    UInt16 RecByteCount = (UInt16) (((UInt16) REC_BUFF[offset + 3]) << 8) | (REC_BUFF[offset + 2]);
                    ReceivedBuffLen = RecByteCount;
                    PC_Debug(ReceivedBuffLen, (UInt16*) "--->>> There is a packet. Translating Packet.");
                    AppLayerTranslatePacket(&REC_BUFF[offset], &ReceivedBuffLen);
                    //                    IPMyIP = DHCP_ClientIP = DHCP_YourIP;

                    __delay_ms(1000);

                    if (EthTypeLen == 0x0800) {//IPv4
                        if (IPProtocol == 0x11) {
                            if (UDPSourcePort == 0x44 && UDPDestinationPort == 0x43) {//bootps and bootpc
                                switch (DHCP_Last_State) {
                                    case 0x01:
                                        PC_Debug(0x0D0A, (UInt16*) "\t\t\tDHCP  Discover");

                                        memset(SEND_BUFF, '\0', DHCPDiscoverPacketLen);
                                        AppLayerPreparingDHCPDiscoverPacket(SEND_BUFF, &Len);
                                        DHCPDiscoverPacketLen = Len;

                                        PC_Debug(0x0D0A, (UInt16*) "--->>> Transmiting a DHCP Discover Packet....");
                                        AppLayerSendPacket(DHCPPacketStartPointer, DHCPDiscoverPacketLen, SEND_BUFF, &Len, 1); // Transmit ONLY
                                        EthernetState = EthernetStateNOTREADY;

                                        break;
                                    case 0x02:
                                        PC_Debug(0x0D0A, (UInt16*) "\t\t\tDHCP  Offer");

                                        memset(SEND_BUFF, '\0', DHCPDiscoverPacketLen);
                                        AppLayerPreparingDHCPRequestPacket(SEND_BUFF, &Len);
                                        DHCPDiscoverPacketLen = Len;

                                        PC_Debug(0x0D0A, (UInt16*) "--->>> Transmiting a DHCP Request Packet....");
                                        AppLayerSendPacket(DHCPPacketStartPointer, DHCPDiscoverPacketLen, SEND_BUFF, &Len, 1); // Transmit ONLY
                                        EthernetState = EthernetStateNOTREADY;

                                        break;
                                    case 0x03:
                                        PC_Debug(0x0D0A, (UInt16*) "\t\t\tDHCP  Request");
                                        EthernetState = EthernetStateNOTREADY;
                                        break;
                                    case 0x04:
                                        PC_Debug(0x0D0A, (UInt16*) "\t\t\tDHCP  Decline");
                                        EthernetState = EthernetStateNOTREADY;

                                        break;
                                    case 0x05:
                                        PC_Debug(0x0D0A, (UInt16*) "\t\t\tDHCP  Ack");

                                        memset(SEND_BUFF, '\0', DHCP_ARPPacketLen);
                                        AppLayerPreparingDHCPARPReqPacket(SEND_BUFF, &Len);
                                        PC_Debug(0x0D0A, (UInt16*) "--->>> Transmiting an ARP Packet....");
                                        AppLayerSendPacket(DHCP_ARPRespPacketStartPointer, DHCP_ARPPacketLen, SEND_BUFF, &Len, 1); // Transmit ONLY

                                        memset(SEND_BUFF, '\0', DHCP_ARPPacketLen);
                                        AppLayerPreparingDHCPARPRespPacket(SEND_BUFF, &Len);
                                        PC_Debug(0x0D0A, (UInt16*) "--->>> Transmiting an ARP Packet....");
                                        AppLayerSendPacket(DHCP_ARPRespPacketStartPointer, DHCP_ARPPacketLen, SEND_BUFF, &Len, 1); // Transmit ONLY

                                        EthernetState = EthernetStateREADY;

                                        ENC424ChangeRXConfig(0x0059, 0x0000); //any value except zero for enable pass all
                                        //                                        ENC424ChangeRXConfig(0x005B, 0x0000);//multicast is activated too.
                                        //Invalid CRC discard,small packet discard,
                                        //Unicast,Multicast,Broadcast accept.
                                        //any value except zero for enable pass all
                                        PC_Debug(0x0D0A, (UInt16*) "\t\t\tEthernet State is Ready to send and received IPv4 packets...");

                                        //                                        //enableing 1msec Timer Interrupt...
                                        //                                        T2CON |= 0x8000;

                                        ////////////////////////////////////////////////////////////////////////////
                                        memset(SEND_BUFF, '\0', 64);
                                        PC_Debug(0x0D0A, (UInt16*) "--->>> Uploading Data Header Packet....");
                                        Len = 32 * ADCSampleCount;
                                        AppLayerPreparingDataPacket(SEND_BUFF, &Len);

                                        DATAPacketStartPointer = ETXDATAST; // Header size is 42 byte, contains (Ethernet header,IP header, UDP header)
                                        NextTxPacketPointer = ETXDATAST;
                                        DATAPacketLen = 42;
                                        Len = 42; //plus header size

                                        if (AppLayerUploadPacket(DATAPacketStartPointer, DATAPacketLen, SEND_BUFF, &Len, 1))
                                            PC_Debug(0x0D0A, (UInt16*) "Uploading Data Header rty ... TX Buf is full");
                                        offset = 0;

                                        NextTxPacketPointer = ETXDATAST + 42;
                                        ////////////////////////////////////////////////////////////////////////////

                                        break;
                                    case 0x06:
                                        PC_Debug(0x0D0A, (UInt16*) "\t\t\tDHCP  NAck");
                                        EthernetState = EthernetStateNOTREADY;
                                        break;
                                    case 0x07:
                                        PC_Debug(0x0D0A, (UInt16*) "\t\t\tDHCP  Release");
                                        //                                    EthernetState = NRDY;
                                        break;
                                    case 0x08:
                                        PC_Debug(0x0D0A, (UInt16*) "\t\t\tDHCP  Informational");
                                        //                                    EthernetState = NRDY;
                                        break;
                                }

                            }
                        }

                    }
                    offset += RecByteCount + 8;
                }

                break;
            }
            case EthernetStateREADY:
            {
                if (ADCReady) {
                    //                    //                    //                    PC_Debug(mSecCounter, (UInt16*) "\t\t\t  ADC Ready at milli Sec    ");
                    //                    //
                    //                    //                    if (!ADCSampleNumber) {
                    //                    //                        NextTxPacketPointer = ETXDATAST + 42;
                    //                    //
                    //                    //                        memset(SEND_BUFF, '\0', SEND_BUFLEN);
                    //                    //                        Len_Stable = 0;
                    //                    //
                    //                    //                    }
                    //                    //
                    //                    //                    //                    PC_Debug(ADCSampleNumber + 1, (UInt16*) "ADC Sampling...");
                    //                    //                    //                    ADCON1 |=0x0002;
                    //                    //                    //                    while (!(ADCON1 & 0x0001));
                    //                    //
                    //                    //                    //                    PC_Debug(0x0A0D, (UInt16*) "ADC Rdy Samples are done...");
                    //                    //                    //conversion is done
                    //                    //
                    //                    //                    ADCReady = 0;
                    //                    //                    ADCSampleNumber++;
                    //                    //                    AppLayerCollectingData(SEND_BUFF, SEND_BUFLEN, &offset_stable, ADCSampleNumber);
                    //                    //                    //                    offset_stable += 32;
                    //                    if (offset_stable >= 32 * 10) {//ADCSampleCount is never zero because of code line position
                    //                        //ADCSampleNumber % 10 == 0 &&
                    //                        //                        PC_Debug(ADCSampleNumber, (UInt16*) "\t\t\t\t\t\t SampNo  ");
                    //
                    //                        Len_Stable = 32 * 10;
                    //                        DATAPacketLen = 32 * 10;
                    //                        DATAPacketStartPointer = NextTxPacketPointer;
                    //
                    //#ifdef ENC_DEBUG
                    //                        PC_Debug(offset_stable, (UInt16*) "----------offset    ");
                    //                        PC_Debug(DATAPacketStartPointer, (UInt16*) "----------TxPointer    ");
                    //                        PC_Debug(Len_Stable, (UInt16*) "----------Buf Len    ");
                    //                        PC_Debug(DATAPacketLen, (UInt16*) "----------DATA Len    ");
                    //                        //NextTxPacketPointer += 32;
                    //#endif
                    //                        if (AppLayerUploadPacket(DATAPacketStartPointer, DATAPacketLen, SEND_BUFF, &Len_Stable, 1)) {
                    //                            //                            PC_Debug(0x0D0A, (UInt16*) "Uploading Data rty ... TX Buf is full");
                    //                        }
                    //                        if (ADCSampleNumber >= ADCSampleCount) {//50
                    //                            DATAPacketStartPointer = ETXDATAST; // Header size is 42 byte, contains (Ethernet header,IP header, UDP header)
                    //                            DATAPacketLen = (ADCSampleNumber * 32/*each sample has 32 byte*/) + 42;
                    //                            Len_Stable += 42; //plus header size
                    //
                    //                            SChar8 rty = AppLayerUploadPacket(DATAPacketStartPointer, DATAPacketLen, SEND_BUFF, &Len_Stable, 0); // Transmit ONLY
                    //                            //                            PC_Debug(rty, (UInt16*) "Sending Data rty ... ");
                    //                            if (rty)
                    //                                PC_Debug(Len_Stable, (UInt16*) "Transmiting Data Packet Failed ...(count) ");
                    //                            else {
                    //                                PC_Debug(Len_Stable, (UInt16*) "Transmiting Data Packet Success ...(count) ");
                    //                                Len_Stable = 0;
                    //                                ADCSampleNumber = 0;
                    //                                memset(SEND_BUFF, '\0', SEND_BUFLEN);
                    //                                NextTxPacketPointer = ETXDATAST + 42;
                    //                                offset_stable = 0;
                    //                            }
                    //                        }
                    //                        Len_Stable = 0;
                    //                        offset_stable = 0;
                    //                    }
                }
                offset = 0;
                while (rt > 0) {
                    rt--;
                    UInt16 RecByteCount = (UInt16) (((UInt16) REC_BUFF[offset + 3]) << 8) | (REC_BUFF[offset + 2]);
                    ReceivedBuffLen = RecByteCount;
                    //                    PC_Debug(ReceivedBuffLen, (UInt16*) "--->>> There is a packet. Translating Packet.");
                    AppLayerTranslatePacket(&REC_BUFF[offset], &ReceivedBuffLen);
                    //                    IPMyIP = DHCP_ClientIP = DHCP_YourIP;

                    if (EthTypeLen == 0x0806) {//ARP
                        memset(SEND_BUFF, '\0', DHCP_ARPPacketLen);
                        AppLayerPreparingDHCPARPRespPacket(SEND_BUFF, &Len);
                        PC_Debug(0x0D0A, (UInt16*) "--->>> Transmiting an ARP Packet....");
                        AppLayerSendPacket(DHCP_ARPRespPacketStartPointer, DHCP_ARPPacketLen, SEND_BUFF, &Len, 1); // Transmit ONLY

                    }
                    offset += RecByteCount + 8;
                    __delay_us(1);
                }
                break;
            }
        }
        __delay_us(1);
        if (mSecCounter / 2000 > i) {
            //            if (EthernetState == EthernetStateREADY) {
            //                memset(SEND_BUFF, '\0', DHCP_ARPPacketLen);
            //                AppLayerPreparingDHCPARPRespPacket(SEND_BUFF, &Len);
            //                PC_Debug(0x0D0A, (UInt16*) "--->>> Transmiting an ARP Packet....");
            //                AppLayerSendPacket(DHCP_ARPRespPacketStartPointer, DHCP_ARPPacketLen, SEND_BUFF, &Len, 1); // Transmit ONLY
            //            }
            i = mSecCounter / 2000;
            //            PC_Debug(mSecCounter, (UInt16*) "--->>> mSecCounter......");
            if (FailOpCount > 10) {
                ENC424DriverResetPHY();
                __delay_us(100);
                FailOpCount = 0;
            }
            //            PC_Debug(0x0D0A, (UInt16*) "--->>> Checking If Received any Packets....");
            ENC424ReadESTAT(&ret);
            //            PC_Debug(ret, (UInt16*) "\t\t\t\t\tReading ESTAT.");
            rt = (UChar8) ret;
            PC_Debug(rt, (UInt16*) "\t\t\tany packet is to read (ESTAT)? ");

            //        if (!(ret & 0x4000/*Flow Control is busy*/) || (ret & 0x2000/*RXBUSY*/) || !(ret & 0x1000/*No CLKRDY*/) || !(ret & 0x0100/*No PHYLNK*/)) {
            //            PC_Debug(0x0d0a, (UInt16*) "\t\t\t FC is busy or Device not ready.");
            if ((ret & 0x2000/*RXBUSY*/) || !(ret & 0x1000/*No CLKRDY*/) || !(ret & 0x0100/*No PHYLNK*/)) {
                PC_Debug(0x0D0A, (UInt16*) "\t\t\t Device is not ready.");
                while (rt--)
                    ENC424DriverPacketCountDecrement();
                ENC424ResetInterrupt();
                if ((ret & 0x00FF))
                    FailOpCount++;
                __delay_us(1);
                rt = 0;
                //                continue;

            } else if (ret & 0x8000) {
                UInt16 eir = 0;
                ENC424ReadEIR(&eir);
                if ((eir & 0x0002) || (eir & 0x0800)) {//An RX packet was dropped ,,,, PHY link is changed...
                    PC_Debug(0x0d0a, (UInt16*) "\t\t\tRx packet was dropped or no link"); //reset interrupt
                    while (rt--)
                        ENC424DriverPacketCountDecrement();
                    ENC424ResetInterrupt();
                    FailOpCount++;
                    __delay_us(1);
                    rt = 0;

                    //                    continue;
                }
            }
            if (!(ret & 0x00ff)) {
                PC_Debug((UChar8) ret, (UInt16*) "\t\t\tNo received packet exist.");
                //            continue;
            }

            if ((ret & 0x00FF)) {

                ReceivedBuffLen = REC_BUFLEN;
                memset(REC_BUFF, '\0', REC_BUFLEN);
                rt = AppLayerReceivePacket(REC_BUFF, &ReceivedBuffLen);
                if (rt == -3) {
                    ENC424ResetRXBuffer();
                    //                    continue;
                } else if (rt == -1) {
                    PC_Debug(0x0D0A, (UInt16*) "--->>> There is no packet");
                    //                    continue;
                }
                //            if (rt != (UChar8) ret)
                //                ENC424ResetRXBuffer();
            }
        }
    }
}

SChar8 AppLayerCollectingData(UChar8 * buf, UInt16 len, UInt16 * offset, UChar8 no) {
    // Mac Address used as ID because one device maybe have more than one Ethernet port
    if ((*offset) + 32 >= len) return -1;

    //////////////////////////////////////////////////// ID
    buf[(*offset)++] = 0x00;
    buf[(*offset)++] = 0x00;
    buf[(*offset)++] = (UChar8) (EthMyMAC);
    buf[(*offset)++] = (UChar8) (EthMyMAC >> 8);

    buf[(*offset)++] = (UChar8) (EthMyMAC >> 16);
    buf[(*offset)++] = (UChar8) (EthMyMAC >> 24);
    buf[(*offset)++] = (UChar8) (EthMyMAC >> 32);
    buf[(*offset)++] = (UChar8) (EthMyMAC >> 40);
    //////////////////////////////////////////////////// TIME
    buf[(*offset)++] = 0; //time;
    buf[(*offset)++] = 0; //time;
    buf[(*offset)++] = 0; //time;
    buf[(*offset)++] = 0; //time;

    buf[(*offset)++] = no; //time;
    buf[(*offset)++] = 0; //time;
    buf[(*offset)++] = 0; //time;
    buf[(*offset)++] = 0; //time;
    //////////////////////////////////////////////////// DATA
    buf[(*offset)++] = ADCBUF6 >> 8;
    buf[(*offset)++] = (UChar8) ADCBUF6;

    buf[(*offset)++] = ADCBUF0 >> 8;
    buf[(*offset)++] = (UChar8) ADCBUF0;

    buf[(*offset)++] = ADCBUF1 >> 8;
    buf[(*offset)++] = (UChar8) ADCBUF1;

    buf[(*offset)++] = ADCBUF2 >> 8;
    buf[(*offset)++] = (UChar8) ADCBUF2;

    buf[(*offset)++] = ADCBUF7 >> 8;
    buf[(*offset)++] = (UChar8) ADCBUF7;

    buf[(*offset)++] = ADCBUF3 >> 8;
    buf[(*offset)++] = (UChar8) ADCBUF3;

    buf[(*offset)++] = ADCBUF4 >> 8;
    buf[(*offset)++] = (UChar8) ADCBUF4;

    buf[(*offset)++] = ADCBUF5 >> 8;
    buf[(*offset)++] = (UChar8) ADCBUF5;
    //PIC30F4011ADCGetData(buf, offset);

    return 0;
}

SChar8 AppLayerUploadPacket(UInt16 TxPointer, UInt16 TxLen, UChar8* buf, UInt16* Len, UChar8 Flag) {

    if (Flag)
        return ENC424SendPacketToSRAM(TxPointer, buf, *Len);


    PC_Debug(0x0D0A, (UInt16*) "\t\tSending uploaded Data Packet ... ");
    ENC424Transmit(TxPointer, &TxLen);
    if (TxLen >= *Len) {
        *Len = TxLen;
        return 0;
    } else {
        *Len = TxLen;
        return -1;

    }
}

SChar8 AppLayerSendPacket(UInt16 TxPointer, UInt16 TxLen, UChar8* buf, UInt16* Len, UChar8 Flag) {

    if (Flag)
        if (ENC424SendPacketToSRAM(TxPointer, buf, *Len))
            return -1;


    PC_Debug(0x0D0A, (UInt16*) "\t\tSend Packet ... ");
    ENC424Transmit(TxPointer, &TxLen);
    if (TxLen >= *Len) {
        *Len = TxLen;
        return 0;
    } else {
        *Len = TxLen;
        return -1;

    }
}

SChar8 AppLayerReceivePacket(UChar8* buf, UInt16 * Len) {
    return ENC424ReadSRAM_RXAllPacket(buf, Len);
}

SChar8 AppLayerPreparingDataPacket(UChar8* buf, UInt16 * Len) {
    PC_Debug(0x0D0A, (UInt16*) "Prepating Data packet..........");
    UInt16 offset = 8 + 20 + 14, ret = *Len;

    EthTypeLen = 0x0800;
    //    EthDestinationMAC = EthSourceMAC;
    EthDestinationMAC = 0x0000E319F333F7C8;

    UDPSourcePort = 10123;
    UDPDestinationPort = 10124;

    IPSourceIP = IPMyIP;
    IPDestinationIP = 0xC0A8013D;

    offset = 20 + 14;
    UDPPacketPrepare(buf, ret, &offset, &ret);

#ifdef ENC_DEBUG
    PC_Debug(ret, (UInt16*) "UDP Layer..........");
#endif

    offset = 14;
    IPPacketPrepare(buf, ret, &offset, &ret);

#ifdef ENC_DEBUG
    PC_Debug(ret, (UInt16*) "IP Layer..........");
#endif

    offset = 0;
    EthernetPacketPrepare(buf, ret, &offset, &ret);

#ifdef ENC_DEBUG
    PC_Debug(ret, (UInt16*) "Ethernet Layer..........");
    //    PC_Debug_Buffer((UChar8*) buf, 42);
    //    PC_Debug(42, (UInt16*) "Buffer is ready to Trasmit..........");
#endif
    *Len = 42;
    return 0;
}

SChar8 AppLayerPreparingDHCPDiscoverPacket(UChar8* buf, UInt16 * Len) {

    PC_Debug(0x0D0A, (UInt16*) "Prepating Discover packet..........");


    DHCP_ClientIP = 0;
    DHCP_YourIP = 0;
    DHCP_ServerIP = 0;
    DHCP_GatewayIP = 0;

    UDPSourcePort = 0x44; //68 bootpc
    UDPDestinationPort = 0x43; //67 bootps

    IPDestinationIP = 0xFFFFFFFF;
    IPSourceIP = 0x0000;

    EthTypeLen = 0x0800;
    EthDestinationMAC = 0xFFFFFFFFFFFF;


    //    memset(buf, '\0', buflen);
    UDP_HEADER udpHeader;
    UInt16 offset = 20 + 14 + sizeof (udpHeader), ret = 0;
    DHCPDiscover(buf, 0, &offset, &ret);
    PC_Debug(ret, (UInt16*) "DHCP Discover ..........");

    offset = 20 + 14;
    UDPPacketPrepare(buf, ret, &offset, &ret);
    PC_Debug(ret, (UInt16*) "UDP Layer..........");

    offset = 14;
    IPPacketPrepare(buf, ret, &offset, &ret);
    PC_Debug(ret, (UInt16*) "IP Layer..........");

    offset = 0;
    EthernetPacketPrepare(buf, ret, &offset, &ret);
    PC_Debug(ret, (UInt16*) "Ethernet Layer..........");

    //    PC_Debug_Buffer((UChar8*) buf, ret);
    //    PC_Debug(ret, (UInt16*) "Buffer is ready to Trasmit..........");
    *Len = ret;
    return 0;
}

SChar8 AppLayerPreparingDHCPRequestPacket(UChar8* buf, UInt16 * Len) {

    PC_Debug(0x0D0A, (UInt16*) "Prepating Request packet..........");


    DHCP_ClientIP = 0;
    DHCP_YourIP = 0;
    DHCP_GatewayIP = 0;

    UDPSourcePort = 0x44; //68 bootpc
    UDPDestinationPort = 0x43; //67 bootps

    IPDestinationIP = 0xFFFFFFFF;
    IPSourceIP = 0x0000;

    EthTypeLen = 0x0800;
    EthDestinationMAC = EthSourceMAC;


    //    memset(buf, '\0', buflen);
    UDP_HEADER udpHeader;
    UInt16 offset = 20 + 14 + sizeof (udpHeader), ret = 0;
    DHCPRequest(buf, 0, &offset, &ret);
    PC_Debug(ret, (UInt16*) "DHCP Request ..........");

    offset = 20 + 14;
    UDPPacketPrepare(buf, ret, &offset, &ret);
    PC_Debug(ret, (UInt16*) "UDP Layer..........");

    offset = 14;
    IPPacketPrepare(buf, ret, &offset, &ret);
    PC_Debug(ret, (UInt16*) "IP Layer..........");

    offset = 0;
    EthernetPacketPrepare(buf, ret, &offset, &ret);
    PC_Debug(ret, (UInt16*) "Ethernet Layer..........");

    //    PC_Debug_Buffer((UChar8*) buf, ret);
    //    PC_Debug(ret, (UInt16*) "Buffer is ready to Trasmit..........");
    *Len = ret;
    return 0;
}

SChar8 AppLayerPreparingDHCPARPReqPacket(UChar8* buf, UInt16 * Len) {

    PC_Debug(0x0D0A, (UInt16*) "Prepating Request packet..........");

    EthTypeLen = 0x0806;
    //    EthDestinationMAC = EthSourceMAC;
    IPSourceIP = 0x0000;

    EthDestinationMAC = 0xFFFFFFFFFFFF;
    IPDestinationIP = 0xC0A80101;

    //    memset(buf, '\0', 28 + 14 + 2);

    UInt16 offset = 14, ret = 0;
    DHCPARPReq(buf, 0, &offset, &ret);
    PC_Debug(ret, (UInt16*) "DHCP ARP Request ..........");


    offset = 0;
    EthernetPacketPrepare(buf, ret, &offset, &ret);
    PC_Debug(ret, (UInt16*) "Ethernet Layer..........");

    //    PC_Debug_Buffer((UChar8*) buf, ret);
    //    PC_Debug(ret, (UInt16*) "Buffer is ready to Trasmit..........");
    *Len = ret;
    return 0;
}

SChar8 AppLayerPreparingDHCPARPRespPacket(UChar8* buf, UInt16 * Len) {

    PC_Debug(0x0D0A, (UInt16*) "Prepating Response packet..........");

    EthTypeLen = 0x0806;
    //    EthDestinationMAC = EthSourceMAC;
    EthDestinationMAC = 0x0000E319F333F7C8;
    //    EthDestinationMAC = 0xFFFFFFFFFFFF;
    IPDestinationIP = 0xC0A8013D;
    //    IPDestinationIP = 0xFFFFFFFF;


    UInt16 offset = 14, ret = 0;
    DHCPARPResp(buf, 0, &offset, &ret);
    PC_Debug(ret, (UInt16*) "DHCP ARP Response ..........");


    offset = 0;
    EthernetPacketPrepare(buf, ret, &offset, &ret);
    PC_Debug(ret, (UInt16*) "Ethernet Layer..........");

    //    PC_Debug_Buffer((UChar8*) buf, ret);
    //    PC_Debug(ret, (UInt16*) "Buffer is ready to Trasmit..........");
    *Len = ret;
    return 0;
}

SChar8 AppLayerTranslatePacket(UChar8* buf, UInt16 * Count) {

    if (buf[6] & 0x10)
        PC_Debug(0x0D0A, (UInt16*) "\t\tUnicast Filter Match\t\t");
    if (buf[6] & 0x08)
        PC_Debug(0x0D0A, (UInt16*) "\t\tPattern Match Filter Match\t\t");
    if (buf[6] & 0x04)
        PC_Debug(0x0D0A, (UInt16*) "\t\tMagic Packet™ Filter Match\t\t");
    if (buf[6] & 0x02)
        PC_Debug(0x0D0A, (UInt16*) "\t\tHash Filter Match\t\t");
    if (buf[6] & 0x01)
        PC_Debug(0x0D0A, (UInt16*) "\t\tNot-Me Filter Match\t\t");
    if (buf[5] & 0x80)
        PC_Debug(0x0D0A, (UInt16*) "\t\tRunt Filter Match\t\t");
    if (buf[5] & 0x40)
        PC_Debug(0x0D0A, (UInt16*) "\t\tReceive VLAN Type Detected\t\t");
    if (buf[5] & 0x20)
        PC_Debug(0x0D0A, (UInt16*) "\t\tReceive Unknown Opcode\t\t");
    if (buf[5] & 0x10)
        PC_Debug(0x0D0A, (UInt16*) "\t\tReceive Pause Control Frame\t\t");
    if (buf[5] & 0x08)
        PC_Debug(0x0D0A, (UInt16*) "\t\tReceive Control Frame\t\t");
    if (buf[5] & 0x04)
        PC_Debug(0x0D0A, (UInt16*) "\t\tDribble Nibble\t\t");
    if (buf[5] & 0x02)
        PC_Debug(0x0D0A, (UInt16*) "\t\tReceive Broadcast Packet\t\t");
    if (buf[5] & 0x01)
        PC_Debug(0x0D0A, (UInt16*) "\t\tReceive Multicast Packet\t\t");
    if (buf[4] & 0x80)
        PC_Debug(0x0D0A, (UInt16*) "\t\tReceived Ok\t\t");
    if (buf[4] & 0x40)
        PC_Debug(0x0D0A, (UInt16*) "\t\tLength Out of Range\t\t");
    if (buf[4] & 0x20)
        PC_Debug(0x0D0A, (UInt16*) "\t\tLength Check Error\t\t");
    if (buf[4] & 0x10)
        PC_Debug(0x0D0A, (UInt16*) "\t\tCRC Error\t\t");
    if (buf[4] & 0x04)
        PC_Debug(0x0D0A, (UInt16*) "\t\tCarrier Event Previously Seen\t\t");
    if (buf[4] & 0x01)
        PC_Debug(0x0D0A, (UInt16*) "\t\tPacket Previously Ignored\t\t");
    UInt16 len = *Count;
    //    UInt16 TypeLen = (UInt16) buf[12 + 8] << 8 | buf[13 + 8];

    PC_Debug(*Count, (UInt16*) "\t\t\t\tCount....");
    len -= 8;
    EthernetTranslatePacket(&buf[*Count - len], len);

    if (buf[4] & 0x10)
        PC_Debug(0x0D0A, (UInt16*) "\t\tCRC Error\t\tPacket Droped away....");


    if (EthTypeLen == 0x0800) {
        len -= 14; //ethernet len
        IPTranslatePacket(&buf[*Count - len], len);
        if (IPProtocol == 0x11) {
            len -= sizeof (IP_HEADER); //20 byte
            UDPTranslatePacket(&buf[*Count - len], len);
            if (UDPSourcePort == 0x44 && UDPDestinationPort == 0x43) {//bootps and bootpc
                len -= sizeof (UDP_HEADER); //8 byte
                DHCPTranslatePacket(&buf[*Count - len], len);
                IPMyIP = DHCP_ClientIP = DHCP_YourIP;
                return 0;
            }
            if (UDPSourcePort == 10123 && UDPDestinationPort == 10123) {//bootps and bootpc
                len -= sizeof (UDP_HEADER); //8 byte
                PC_Debug(0x0D0A, (UInt16*) "-------- Message from server");

                return 0;
            }
            //            else
            //                UDPSourcePort = UDPDestinationPort = 0;
        }
        //        else
        //            IPProtocol = 0;
    } else if (EthTypeLen == 0x0806) {
        UInt16 IP1 = ((UInt16) buf[36]) << 8 | buf[37];
        PC_Debug(IP1, (UInt16*) "\t\t\tDest IP1 ");
        UInt16 IP2 = ((UInt16) buf[38]) << 8 | buf[39];
        PC_Debug(IP2, (UInt16*) "\t\t\tDest IP2 ");
        IPSourceIP = ((UInt32) IP1 << 16) | IP2;
    }
    //    else
    //        EthTypeLen = 0;


    return 0;
}


/**
 SChar8 AppLayerPreparingDataPacket2(UChar8 * buf, UInt16 len, UInt16 * offset, UInt16 * wroteCount) {
    if (len + *offset < DataLen)return -1;

    UChar8 tmpByte[7];
    UInt16 offback = *offset;
    //    memset(buf, '\0', 208);

    memcpy(&buf[(*offset)], "<Device>", strlen("<Device>"));
 *offset += strlen("<Device>");

    memcpy(&buf[(*offset)], "  <ID>", strlen("  <ID>"));
 *offset += strlen("  <ID>");

    memcpy(&buf[(*offset)], "Mr.Isfahani+989356444348", strlen("Mr.Isfahani+989356444348"));
 *offset += strlen("Mr.Isfahani+989356444348");

    memcpy(&buf[(*offset)], "  </ID>", strlen("  </ID>"));
 *offset += strlen("  </ID>");

    memcpy(&buf[(*offset)], "  <Time>", strlen("  <Time>"));
 *offset += strlen("  <Time>");

    memcpy(&buf[(*offset)], (UInt64*) & DateTimeNow, sizeof (DateTimeNow));
 *offset += sizeof (DateTimeNow);

    memcpy(&buf[(*offset)], "  </Time>", strlen("  </Time>"));
 *offset += strlen("  </Time>");

    memcpy(&buf[(*offset)], "  <Ports>", strlen("  <Ports>"));
 *offset += strlen("  <Ports>");

    memcpy(&buf[(*offset)], "    <PortB>", strlen("    <PortB>"));
 *offset += strlen("    <PortB>");


    utoa(tmpByte, PORTB, 16);
    memcpy(&buf[(*offset)], tmpByte, 7);
 *offset += 7;

    memcpy(&buf[(*offset)], "    </PortB>", strlen("    </PortB>"));
 *offset += strlen("    </PortB>");

    memcpy(&buf[(*offset)], "    <PortC>", strlen("    <PortC>"));
 *offset += strlen("    <PortC>");

    utoa(tmpByte, PORTC, 16);
    memcpy(&buf[(*offset)], tmpByte, 7);
 *offset += 7;


    memcpy(&buf[(*offset)], "    </PortC>", strlen("    </PortC>"));
 *offset += strlen("    </PortC>");

    memcpy(&buf[(*offset)], "    <PortD>", strlen("    <PortD>"));
 *offset += strlen("    <PortD>");

    utoa(tmpByte, PORTD, 16);
    memcpy(&buf[(*offset)], tmpByte, 7);
 *offset += 7;


    memcpy(&buf[(*offset)], "    </PortD>", strlen("    </PortD>"));
 *offset += strlen("    </PortD>");

    memcpy(&buf[(*offset)], "    <PortE>", strlen("    <PortE>"));
 *offset += strlen("    <PortE>");

    utoa(tmpByte, PORTE, 16);
    memcpy(&buf[(*offset)], tmpByte, 7);
 *offset += 7;

    memcpy(&buf[(*offset)], "    </PortE>", strlen("    </PortE>"));
 *offset += strlen("    </PortE>");

    memcpy(&buf[(*offset)], "    <PortF>", strlen("    <PortF>"));
 *offset += strlen("    <PortF>");

    utoa(tmpByte, PORTF, 16);
    memcpy(&buf[(*offset)], tmpByte, 7);
 *offset += 7;


    memcpy(&buf[(*offset)], "    </PortF>", strlen("    </PortF>"));
 *offset += strlen("    </PortF>");

    memcpy(&buf[(*offset)], "  </Ports>", strlen("  </Ports>"));
 *offset += strlen("  </Ports>");

    memcpy(&buf[(*offset)], "</Device>  ", strlen("</Device>  "));
 *offset += strlen("</Device>  ");

 *wroteCount = *offset - offback;
    return 0;

    //        "<Device_STATUS>"
    //        "  <ID>"
    //        "  </ID>"
    //        "  <Time>"
    //        "  </Time>"
    //        "  <Ports>"
    //        "    <PortB>" PORTB"</PortB>"
    //        "    <PortC>" PORTC"</PortC>"
    //        "    <PortD>" PORTD"</PortD>"
    //        "    <PortE>" PORTE"</PortE>"
    //        "    <PortF>" PORTF"</PortF>"
    //        "  </Ports>"
    //        "</Device_STATUS>  \0"
}

 */