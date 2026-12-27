#include "Sim908.h"


connection con2;
BYTE valid_num[]="+98917xxxxxxx";

SHORT sim900_connect(){
    //++++++++++++++++++++++++++ initializing serial port  &PORTC, 7, 6, 9600, 0
    WORD ret=0;
    BYTE  tmp[7];

    con2._port='c';
    con2._rx=7;
    con2._tx=6;
    con2._baud=2400;
    con2._inverted=0;
    ret=rs232_init(&con2);
    memset(tmp,0,7);
    #ifdef        DEBUG
        IntToStr(ret,tmp);
        lcd("res of connect sim",tmp,7);
    #endif

    return ret;
}
SHORT sim900_init(){
    BYTE  readbuf[32];
    BYTE  tmp[7];
    WORD readbuflen=32;
    SHORT res=0;
    WORD i=0;

    //+CSMS=1 to delivery
    sim900_connect();
    do{
        memset(tmp,0,7);
        readbuflen=32;
        memset(readbuf,0,readbuflen);
        res=sim900_AT(readbuf,&readbuflen);
        #ifdef        DEBUG
            IntToStr(res,tmp);
            lcd("res of AT",tmp,7);
            lcd("AT Buf is",readbuf,readbuflen);
        #endif
        if(i++>2) return res;// escape if it's runs more than 5 times
    }while(res);
    //++++++++++++++++++++++++++++++
    readbuflen=32;
    memset(readbuf,0,readbuflen);
    res=sim900_product_info(readbuf,&readbuflen);
    #ifdef        DEBUG
          IntToStr(res,tmp);
          lcd("res of ATI",tmp,7);
          lcd("ATI Buf is",readbuf,readbuflen);
    #endif
    res=sim900_charset(CSCS_PCCP_CHSET);
    #ifdef        DEBUG
          IntToStr(res,tmp);
          lcd("res of CSCS",tmp,7);
    #endif
    res=sim900_format_sms(CMGF_TEXT_MODE);
    #ifdef        DEBUG
          IntToStr(res,tmp);
          lcd("res of CMGF",tmp,7);
    #endif


    //del All sms
    res= sim900_delete_all_sms();
    #ifdef        DEBUG
          IntToStr(res,tmp);
          lcd("res of delete sms",tmp,7);
          Delay_ms(3000);
    #endif
    /*
    res=sim900_send_sms(valid_num,"\rThis is a test.\rSend your request by choosing a valid code:\r1 for position\r2 for time",87);
    #ifdef        DEBUG
          IntToStr(res,tmp);
          lcd("res of send sms",tmp,7);
    #endif
    */
    return OK;
}

SHORT sim900_AT(BYTE *buf, WORD* buflen){
     BYTE cmd[]="AT\r";
     WORD len=3;
     SHORT res=0;

     rs232_write(cmd,len);
     rs232_write(cmd,len);
     Delay_ms(500);
     res= rs232_write_read(cmd,len,buf,buflen,0x0A,2);
     return res;
}
SHORT sim900_product_info(BYTE *buf, WORD* buflen){
     BYTE cmd[]="ATI\r";// tmp[]={0,0,0,0,0,0,0};
//        resp[32],
     WORD len=4;
//         resplen=32;
     SHORT res=0;
//     memset(resp,0,resplen);
     res= rs232_write_read(cmd,len,buf,buflen,0x0A,2);
     return res;
}
SHORT sim900_send_sms(BYTE *number,BYTE *txt,WORD txtlen){
//AT+CMGS="+989">text<Ctrl+Z>
//AT+CMGS="+989",0x81 0x0D text 0x1A
//+CMGS:value\rOK
// AT+CGS=\"+98917xxxxxxx\",\rTest Message\r

     BYTE  cmd[177],
         resp[16],
         tmp[]={0,0,0,0,0,0,0};

     WORD cmdlen=177,
         resplen=16;

     SHORT res=0;

     if(txtlen>cmdlen-17-1) return ERROR;
     memset(cmd,0,cmdlen);

     memcpy(cmd,"AT+CMGS=\"",9);
     memcpy(&cmd[9],number,13);
     cmd[22]='\"';
     cmd[23]='\r';
     cmdlen=24;
     #ifdef    DEBUG
           lcd("CMGS to send",cmd,25);
     #endif
     //writing AT+CMGS="<number>"\r
     rs232_write(cmd,cmdlen);
     #ifdef    DEBUG
           lcd("text to send",txt,txtlen);
     #endif
     Delay_ms(3000);
     rs232_write(txt,txtlen);
     Delay_ms(1000);
     //tmp[0]=0x0D;
     tmp[0]=0x1A;
     //tmp[2]=0x1B;
     rs232_write(tmp,1);
//     Soft_UART_Write(0x1A);

     /*
     memset(cmd,0,25);
     memset(resp,0,resplen);

     memcpy(cmd,txt,txtlen);
     cmdlen=txtlen;

     cmd[cmdlen++]=0x0D;
     cmd[cmdlen++]=0x1A;
     // writing  <txt> and read response
     res = rs232_write_read(cmd,cmdlen,resp,&resplen,0x0A,2);
     #ifdef       DEBUG
        IntToStr(res,tmp);
        lcd("AT+CMGS returns :",tmp,7);
        lcd("CMGS Buf is :",resp,resplen);
     #endif

     */
     return res;
}

SHORT sim900_charset(BYTE *charset){
    //AT+CSCS="GSM"
      BYTE  cmd[18],
         resp[32],
         tmp[]={0,0,0,0,0,0,0};

      WORD resplen=32,
         i=0;
      SHORT res=0;

      memset(resp,0,resplen);
      memcpy(cmd,"AT+CSCS=\"",9);
      while(charset[i]!='\0')
         i++;
      memcpy(&cmd[9],charset,i);
      cmd[9+i++]='\"';
      cmd[9+i++]=0x0D;

     // writing AT+CSCS="<format>"\r
     res = rs232_write_read(cmd,i+9,resp,&resplen,0x0A,2);
     #ifdef       DEBUG
        IntToStr(res,tmp);
        lcd("AT+CSCS returns :",tmp,7);
        lcd("CSCS Buf is :",resp,resplen);
     #endif
     return res;
}

SHORT sim900_format_sms(BYTE mode){
      //AT+CMGF=1
      BYTE  cmd[12],
          resp[32],
          tmp[]={0,0,0,0,0,0,0};

      WORD cmdlen=12,
          resplen=32;
      SHORT res=0;

      memset(cmd,0,cmdlen);
      memset(resp,0,resplen);
      memcpy(cmd,"AT+CMGF=",8);
      cmd[8]=mode;
      cmd[9]=0x0D;
      cmdlen=10;
      // writing AT+CSCS="<format>"\r
      res = rs232_write_read(cmd,cmdlen,resp,&resplen,0x0A,2);
      #ifdef       DEBUG
         IntToStr(res,tmp);
         lcd("AT+CMGF returns :",tmp,7);
         lcd("CMGF Buf is :",resp,resplen);
      #endif
      return res;
}
SHORT sim900_delete_all_sms(){
     BYTE  tmp[]={0,0,0,0,0,0,0};
     BYTE  ATCMGDA[]="AT+CMGDA=\"DEL ALL\"\r";
     BYTE  readbuf[32];

     WORD ATCMGDAlen=19;
     WORD readbuflen=32;
     SHORT res=0;

     memset(readbuf,0,readbuflen);
     res= rs232_write_read(ATCMGDA,ATCMGDAlen,readbuf,&readbuflen,0x0A,2);
      #ifdef       DEBUG
            IntToStr(res,tmp);
            lcd("res of delete",tmp,7);
            lcd("buf of delete",readbuf,readbuflen);
      #endif
      return res;
}


SHORT sim900_wait_sms(){
      const WORD _buflen=128;
      BYTE  readbuf[_buflen],
          sms[_buflen],
          phoneno[15],
          valid_phone[15],
          tmp[]={0,0,0,0,0,0,0},
          writebuf[]="AT+CMGR=1\r";


      WORD readbuflen=_buflen,
          smslen=_buflen,
          writebuflen=10;

      SHORT res=0;
      gpmsg msg;
      WORD cmd=0;

      memset(&msg,0,sizeof(gpmsg));
      memset(readbuf,0,readbuflen);
      memset(sms,0,smslen);
      memset(phoneno,0,15);
      memset(valid_phone,0,15);
      //reading sms record 1, do suitable command and delete it
      rs232_write(writebuf,writebuflen);// to change status of sms to read rec instead of unread rec
      Delay_ms(2000);
      res = rs232_write_read(writebuf,writebuflen,sms,&smslen,0x0A,3);
      if(smslen<32)
           return 0;
      memcpy(phoneno,&sms[31],13);
      #ifdef        DEBUG
            IntToStr(res,tmp);
            lcd("Res of read SMS",tmp,7);
            /*for(res=0;res<smslen;res++){
                lcd("SMS IS :",&sms[res],1);
                Delay_ms(500);
            }
            Delay_ms(5000);*/
            lcd("phone no is :",phoneno,13);
            Delay_ms(2500);
            lcd("Text SMS IS:",&sms[smslen-8],1);
            Delay_ms(5000);
      #endif

      memcpy(valid_phone,valid_num,13);// setting valid phone no to compare
      res=memcmp(phoneno,valid_phone,13);
      #ifdef        DEBUG
            lcd("valid phone :",valid_phone,13);
            Delay_ms(1500);
            IntToStr(res,tmp);
            lcd("Res of compare",tmp,7);
            Delay_ms(1500);
      #endif

      if(res==0){
          //memset(tmp,0,7);
          //memcpy(tmp,&readbuf[84],1);
          //cmd=atoi(tmp);
          //+++++++++++++++++++++++++
          PORTD.F0=1;
          PORTD.F1=0;
          //+++++++++++++++++++++++++
          lcd("Success","Sending sms",11);

          gps_init();
          Delay_ms(5000);
          //blink();
          //memset(readbuf,0,readbuflen);
          res=gps_specify_messages(readbuf,&readbuflen,&msg);
          #ifdef        DEBUG
              IntToStr(res,tmp);
              lcd("res specify MSG",tmp,7);
              //lcd("Time to be send",msg.GGA.UTCTime,11);
          #endif

          switch(sms[smslen-8]){
               case '1':             //send position
               {
                    //+++++++++++++++++++++++++
                    PORTD.F0=0;
                    PORTD.F1=1;
                    //+++++++++++++++++++++++++
                    sim900_connect();
                    readbuflen=_buflen;
                    memset(readbuf,0,readbuflen);
                    memcpy(readbuf,msg.GGA.Latitude,10);
                    readbuf[10]=',';
                    memcpy(&readbuf[11],msg.GGA.Longitude,10);

                    res=sim900_send_sms(valid_num,readbuf,22);

                    break;
               }
               case '2':              //send time
               {
                    //+++++++++++++++++++++++++
                    PORTD.F0=0;
                    PORTD.F1=1;
                    //+++++++++++++++++++++++++
                    sim900_connect();
                    readbuflen=_buflen;
                    memset(readbuf,0,readbuflen);
                    memcpy(readbuf,msg.GGA.UTCTime,10);

                    res=sim900_send_sms(valid_num, readbuf,11);

                    break;
               }
               default:
               {
                   lcd("error","SMS doesn't contains valid command",34);

               }

          }
          Delay_ms(2000);              // the delay should be exist to run delete sms
          //TODO : delete sms in record 1
          //del All sms
          res= sim900_delete_all_sms();
          #ifdef        DEBUG
                IntToStr(res,tmp);
                lcd("res of delete sms",tmp,7);
                Delay_ms(3000);
          #endif
      }

      return 0;
}