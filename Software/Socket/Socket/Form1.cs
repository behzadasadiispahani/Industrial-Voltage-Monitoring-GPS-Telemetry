using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Drawing.Drawing2D;
using System.Linq;
using System.Net;
using System.Net.NetworkInformation;
using System.Net.Sockets;
using System.Text;
using System.Threading;
using System.Threading.Tasks;
using System.Windows.Forms;

namespace Socket
{
    public partial class Form1 : Form
    {
        enum MachineState : byte
        {
            Idle,
            Connecting,
            Connected,
            Receveing,
            Sending,
        }
        MachineState State;
        public Form1()
        {
            InitializeComponent();
            dev = new Device();
            Server = new UdpClient();
            RemoteIP = new IPEndPoint(IPAddress.Any, 10124);
            //RemoteIP = new IPEndPoint(IPAddress.Parse("192.168.1.65"), 10123);
            // Server.Client.Bind(RemoteIP);

            Server.Client.ReceiveTimeout = 1;
            Server.Client.SendTimeout = 1;
            State = MachineState.Idle;
            tmr100.Enabled = false;

            // Received();
            lbl.Width = 660;
            lbl.Height = 460;
            for (int i = 0; i < totalLen; i++)
            {//
                Ach1Points[i] = new Point((int)(i * (1 / freq/4) * 1000), 220);
                Ach1Types[i] = (byte)PathPointType.Line;
            }

            new Thread(() => Received()) { IsBackground = true, Name = "CheckThread", Priority = ThreadPriority.Normal, ApartmentState = ApartmentState.STA }.Start();


        }
        Device dev;


        bool messageReceived = false;
        byte[] receivedByte = null;
        UdpClient Server;
        IPEndPoint RemoteIP;
        private void button1_Click(object sender, EventArgs e)
        {
            if (State != MachineState.Connected || State != MachineState.Connecting)
            {
                State = MachineState.Connecting;
            }
            textBox1.Text += string.Format("Connecting to address : {0}\r\n", RemoteIP.Address.ToString());

            //Received();
        }

        private void button2_Click(object sender, EventArgs e)
        {
            textBox1.Text += string.Format("Sending...\r\n");
            if (State != MachineState.Sending)
            {
                State = MachineState.Sending;
            }
            //Received();

        }

        private void button4_Click(object sender, EventArgs e)
        {
            textBox1.Text += string.Format("Receiving...\r\n");

            if (State != MachineState.Receveing)
            {
                State = MachineState.Receveing;

            }
            tmr100.Enabled = true;

        }

        private void button3_Click(object sender, EventArgs e)
        {
            textBox1.Text += string.Format("Idle...\r\n");
            if (State != MachineState.Idle)
            {
                State = MachineState.Idle;

            }
            tmr100.Enabled = false;

            //Received();
        }

        public void Received()
        {
            while (true)
            {
                //dev = new Device();
                switch (State)
                {
                    case MachineState.Connecting:
                        //Server.Connect(RemoteIP);
                        Server.Client.Bind(RemoteIP);
                        //Server.BeginReceive(new AsyncCallback(received), null);
                        //Server.Client.Listen(2);
                        //Server.Client.Accept();
                        State = MachineState.Idle;

                        break;
                    case MachineState.Connected:

//                        textBox1.Text += string.Format("Connected to...\r\n");
                        //State = MachineState.Connected;

                        break;

                    case MachineState.Receveing:
                        //textBox1.Text += string.Format("Receiving...\r\n");
                        while (true)
                        {
                            //Thread.Sleep(100);
                            try
                            {
                                //dev = new Device();
                                byte[] rece = Server.Receive(ref RemoteIP);
                                if (rece != null) { dev = Device.Parse(rece); flag = true; }
                                else { flag = false; }
                                //    byte[] rece = new byte[] {  0x0,0x0,0x0,0x0,0x0,0x0,
                                //0x0,0x0,0x1F,0xE2,0x3D,0xC4,0x5B,0xA6,
                                //0x00,0x01,0x1E,0xE1,0xD2,0x2D,0xC3,0x3C,
                                //0xFF,0x11,0xEE,0x22,0xCC,0x33,0xDD,0x44,
                                //0x55,0xAA,0x66,0xBB,0xAB,0xCD,0xEF,0x78};
                                //    dev=Device.Parse(rece);
                            }
                            catch { flag = false; };
                            
                            if (State != MachineState.Receveing)
                                break;
                        }

                        break;

                    case MachineState.Sending:
                        byte[] data = Encoding.ASCII.GetBytes("Hello David.How are you?Is All OK?");
                        Server.Send(data, data.Length, new IPEndPoint(IPAddress.Parse("192.168.1.63"), 10123));
                        //State = MachineState.Sending;

                        break;
                    case MachineState.Idle:
                        
                        //State = MachineState.Idle;

                        break;

                }
            }

            
        }
        int amplitude = 100;

        int level = 220;
        double phase = 0;
        double freq = 50;
        bool flag = false;
        float scale = 100;
        
        const int totalLen = 720;       
        
        Point[] Ach1Points = new Point[totalLen];
        byte[] Ach1Types = new byte[totalLen];

        private void lbl_Paint(object sender, PaintEventArgs e)
        {
            phase = (phase / 360.0d) * Math.PI * 2;
            //ResetConf();
            //if (level > lbl.Height - 40) level = lbl.Height - 40;
            //if (level < lbl.Top + 20) level = lbl.Top + 20;
            //if(amplitude>)

            //drawing table
            Pen wavePen = new Pen(Color.DarkRed, 2);
            Pen wavePen2 = new Pen(Color.DarkBlue, 2);
            Pen netPen = new Pen(Color.White, 1);
            Pen netBoldPen = new Pen(Color.Gray, 1);

            e.Graphics.FillRectangle(Brushes.LightBlue, new Rectangle(0, 0, lbl.Width, lbl.Height));
            for (int i = 40; i < lbl.Width - 10; i += 20) { e.Graphics.DrawLine(netPen, i, 20, i, lbl.Height - 40); }//vertical
            for (int i = 20; i < lbl.Height - 20; i += 20) { e.Graphics.DrawLine(netPen, 40, i, lbl.Width - 20, i); }//Horizontal
            for (int i = 40; i < lbl.Width - 10; i += 20) { if ((i + 10) % 25 == 0) { e.Graphics.DrawLine(netBoldPen, i, 20, i, lbl.Height - 40); } }
            for (int i = 20; i < lbl.Height - 10; i += 20) { if ((i - 20) % 25 == 0) { e.Graphics.DrawLine(netBoldPen, 40, i, lbl.Width - 20, i); } }

            ///////////////////////////////////////////////////////
            GraphicsPath path = new GraphicsPath(Ach1Points, Ach1Types);
            e.Graphics.DrawPath(wavePen, path);
            ///////////////////////////////////////////////////////
            e.Graphics.FillRectangle(Brushes.LightBlue, new Rectangle(0, 0, 40, lbl.Height));//LightSkyBlue
            e.Graphics.FillRectangle(Brushes.LightBlue, new Rectangle(lbl.Width - 20 + 1, 0, lbl.Width, lbl.Height));//LightSkyBlue

            e.Graphics.FillRectangle(Brushes.LightBlue, new Rectangle(0, 0, lbl.Width, 20 - 0));//LightSkyBlue
            e.Graphics.FillRectangle(Brushes.LightBlue, new Rectangle(0, lbl.Height - 40 + 1, lbl.Width, lbl.Height));//LightSkyBlue

            for (int i = 10, j = 20; i < lbl.Height; i += 100, j -= 10) { e.Graphics.DrawString(j.ToString().PadLeft(2), new Font("Times New Roman", 10), Brushes.Gray, 10, i); }//Horizontal
            for (int i = 20, j = 6; i < lbl.Width; i += 100, j -= 1) { e.Graphics.DrawString(j.ToString() + "Sec", new Font("Times New Roman", 10), Brushes.Gray, i, lbl.Height - 30); }

            if (State != MachineState.Idle)
                e.Graphics.DrawString("Ach1", new Font("Times New Roman", 8), Brushes.Green, 70, lbl.Height - 20);
            else
                e.Graphics.DrawString("Ach1", new Font("Times New Roman", 8), Brushes.Red, 70, lbl.Height - 20);
            ///////////////////////////////////////////////////////

        }

        public void Show(ref Device dev)
        {
            //dev = new Device();
            if (!flag) {
                dev.ID = 0;

                dev.DateTime = "";
                dev.Latitude = "";
                dev.Longitude = "";

                dev.AnalogChannel[0] = 0;
                dev.AnalogChannel[1] = 0;
                dev.AnalogChannel[2] = 0;
                dev.AnalogChannel[3] = 0;

                dev.DigitalChannel[0] = 0;
                dev.DigitalChannel[1] = 0;
                dev.DigitalChannel[2] = 0;
                dev.DigitalChannel[3] = 0;
            }
            //TimeSpan.TicksPerSecond
            StringBuilder str = new StringBuilder();
            DateTime datetime = new DateTime();
            textBox3.Text = "";

            str.AppendLine();
            str.AppendLine(string.Format("ID(MAC)  {0:X}", dev.ID));

            DateTime.TryParse(dev.DateTime, out datetime);
            str.AppendLine(string.Format("Time      {0:\r\n\tyyyy-MM-dd\r\n\tHH:mm:ss.fff}\r\n", datetime));

            str.AppendLine(string.Format("Latitude  {0}\r\n", dev.Latitude));
            str.AppendLine(string.Format("Longitude {0}\r\n",  dev.Longitude));

            str.AppendLine(string.Format("A Ch1  \t{0:f} vAC\r\n", (dev.AnalogChannel[0] )));
            str.AppendLine(string.Format("A Ch2  \t{0:f} vAC\r\n", (dev.AnalogChannel[1] )));
            str.AppendLine(string.Format("A Ch3  \t{0:f} vAc\r\n", (dev.AnalogChannel[2] )));
            str.AppendLine(string.Format("A Ch4  \t{0:f} vAC\r\n", (dev.AnalogChannel[3] )));

            str.AppendLine(string.Format("D Ch1  \t{0:f} vDC\r\n", (dev.DigitalChannel[0] )));
            str.AppendLine(string.Format("D Ch2  \t{0:f} vDC\r\n", (dev.DigitalChannel[1] )));
            str.AppendLine(string.Format("D Ch3  \t{0:f} vDC\r\n", (dev.DigitalChannel[2] )));
            str.AppendLine(string.Format("D Ch4  \t{0:f} vDC\r\n", dev.DigitalChannel[3] ));

            textBox3.Text = str.ToString();

            //int Voltdiv = 3;
            for (int i = 0; i < totalLen; i++)
            {
                //totalPoints[i].Y = (int)((float)Math.Sin((2*Math.PI*freq) + 50*i)* (int)dev.AnalogChannel[0]/Voltdiv)+220;
                //totalPoints[i].Y = (int)((float)Math.Sin((2 * Math.PI * freq) + 50 * i) * ((int)dev.AnalogChannel[0] + amplitude) / (int)scale/100) + level;
                Ach1Points[i].Y = (int)((float)Math.Sin((2 * Math.PI * freq) + 50 * i) * ((int)dev.AnalogChannel[0] * scale / 100)) + level;
                Ach1Points[i].X=(int)(i * (1 / freq / 4) * 1000);
            }



        }

        private void tmr100_Tick(object sender, EventArgs e) {  Show(ref dev);lbl.Refresh(); }



        private void button5_Click(object sender, EventArgs e)
        {
            float no = 0;
            if (!float.TryParse(txtScale.Text, out no)) return;
            //amplitude =  (int)no;
            scale = no;

        }

        private void button6_Click(object sender, EventArgs e)
        {
            int no = 0;
            if (!int.TryParse(txtFreq.Text, out no)) return;
            freq = no;
        }

        private void button7_Click(object sender, EventArgs e)
        {
            int no = 0;
            if (!int.TryParse(txtLevel.Text, out no)) return;
            level = no+220;

        }
    }



    public class Device
    {
        const int ZeroPaddingCount = 6;
        const int AchCount = 4;
        const int DchCount = 4;
        public Device()
        {
            /////////////////////////////////////////////////////////////////
            ZeroPadding = new byte[ZeroPaddingCount];
            for (int i = 0; i < ZeroPaddingCount; i++) { ZeroPadding[i] = 0; }
            /////////////////////////////////////////////////////////////////
            //ID = new Int64();
            ID = 0;
            /////////////////////////////////////////////////////////////////
            //Time = new Int64();
            DateTime = "";
            /////////////////////////////////////////////////////////////////
            Latitude = "";
            /////////////////////////////////////////////////////////////////
            Longitude = "";
            /////////////////////////////////////////////////////////////////
            AnalogChannel = new float[AchCount];
            for (int i = 0; i < AchCount; i++) { AnalogChannel[i] = 0; }
            /////////////////////////////////////////////////////////////////
            DigitalChannel = new float[DchCount];
            for (int i = 0; i < DchCount; i++) { DigitalChannel[i] = 0; }

        }
        private byte[] ZeroPadding;
        public UInt64 ID;
        public string DateTime;
        public string Latitude;
        public string Longitude;
        //public UInt16[] AnalogChannel;
        public float[] AnalogChannel;
        public float[] DigitalChannel;


        public static Device Parse(byte[] var)
        {

            Device dev = new Device();
            if (var.Length < 78) { Console.WriteLine("Not valid packet Length..."); return dev; }
            for (int i = 0; i < 6; i++)
                if (var[i] != 0) return null;

            /*
             
                            0x0,0x0,0x0,0x0,0x0,0x0,
                            0x0,0x0,0x1F,0xE2,0x3D,0xC4,0x5B,0xA6,
                            0xF0,0x0F,0x1E,0xE1,0xD2,0x2D,0xC3,0x3C,
                            0xFF,0x11,0xEE,0x22,0xCC,0x33,0xDD,0x44,
                            0x55,0xAA,0x66,0xBB,0xAB,0xCD,0xEF,0x78
             
             */
            for (int i = 6, j = 56; i < 6 + 8; i++, j -= 8) { dev.ID |= ((UInt64)var[i]) << j; }

            dev.DateTime = Encoding.ASCII.GetString(var, 14, 24).TrimEnd('\0');
            dev.Latitude = Encoding.ASCII.GetString(var, 38, 12).TrimEnd('\0');
            dev.Longitude = Encoding.ASCII.GetString(var, 50, 12).TrimEnd('\0');


            //dev.DateTime = BitConverter.ToString(var, 14, 24);
            //dev.Latitude = BitConverter.ToString(var, 38, 12);
            //dev.Longitude = BitConverter.ToString(var, 50, 12);

            for (int i = 62, x = 0; i < 62 + 8; i += 2, x++) { dev.AnalogChannel[x] = ((float)((UInt16)((UInt16)((Int16)var[i] << 8) | (UInt16)((Int16)var[i + 1]))) * ((float)5 / 1023) / 2200 * 500000); }
            for (int i = 70, x = 0; i < 70 + 8; i += 2, x++) { dev.DigitalChannel[x] = ((float)((UInt16)((UInt16)((Int16)var[i] << 8) | (UInt16)((Int16)var[i + 1]))) * ((float)5 / 1023) / ((float)10 / 120)); }


            return dev;

        }








    }
}
