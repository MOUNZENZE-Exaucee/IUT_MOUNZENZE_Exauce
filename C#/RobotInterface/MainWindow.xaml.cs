using System.Dynamic;
using System.IO;
using System.IO.Ports;
using System.Text;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Data;
using System.Windows.Documents;
using System.Windows.Input;
using System.Windows.Media;
using System.Windows.Media.Imaging;
using System.Windows.Media.TextFormatting;
using System.Windows.Navigation;
using System.Windows.Shapes;
using System.Windows.Threading;
using ExtendedSerialPort_NS;


namespace RobotInterface
{
    /// <summary>
    /// Interaction logic for MainWindow.xaml
    /// </summary>
    public partial class MainWindow : Window
    {
        ExtendedSerialPort serialPort1;
        string receivedText = "";
        DispatcherTimer timerAffichage;
        Robot robot = new Robot();


        public MainWindow()
        {
            InitializeComponent();
            serialPort1 = new ExtendedSerialPort("COM8", 115200, Parity.None, 8, StopBits.One);
            //serialPort1.Open();
            //serialPort1 = new ReliableSerialPort("COM8", 115200, Parity.None, 8, StopBits.One);
            serialPort1.DataReceived += SerialPort1_DataReceived;
            serialPort1.Open();
            timerAffichage = new DispatcherTimer();
            timerAffichage.Interval = new TimeSpan(0, 0, 0, 0, 100);
            timerAffichage.Tick += TimerAffichage_Tick;
            timerAffichage.Start();

            //BouttonEnvoyer.MouseEnter += BouttonEnvoyer_MouseEnter; ;

        }

        //Random rnd = new Random();

        /*private void BouttonEnvoyer_MouseEnter(object sender, MouseEventArgs e)
        {
            Color couleurAleatoire = Color.FromArgb(
            (byte)rnd.Next(256), // Alpha
            (byte)rnd.Next(256), // Rouge
            (byte)rnd.Next(256), // Vert
            (byte)rnd.Next(256)  // Bleu
            );
            BouttonEnvoyer.Background = new SolidColorBrush(couleurAleatoire);
        }*/


        private void TimerAffichage_Tick(object? sender, EventArgs e)
        {
            //Toutes les 100 ms on lance cette fonction
            while (robot.byteListReceived.Count > 0)
            {
                byte b = robot.byteListReceived.Dequeue();
                TextBoxReception.Text += b.ToString("X2") + " " ;

            }
            //if(robot.receivedText != "")
            //{
            //    TextBoxReception.Text += robot.receivedText;
            //    robot.receivedText = "";
            //}
        }

        bool toggleColor = false;

        private void BouttonEnvoyer_Click(object sender, RoutedEventArgs e)
        {
            //Sendmesage();
            //TextBoxReception.Text = TextBoxReception.Text + '\n';
            SendSerialmessage();
            toggleColor = !toggleColor;
            if (toggleColor)
                BouttonEnvoyer.Background = Brushes.RoyalBlue;
            else 
                BouttonEnvoyer.Background = Brushes.Beige;
        }

        private void TexteBoxEmission_KeyUp(object sender, KeyEventArgs e)
        {
            if (e.Key == Key.Enter) {
                //Sendmesage();
                SendSerialmessage();
            }
        }
        public void Sendmesage()
        {
            TextBoxReception.Text = TextBoxReception.Text + "Reçu: " + TexteBoxEmission.Text;

            TexteBoxEmission.Text = "";
        }

        public void SendSerialmessage()
        {
            serialPort1.WriteLine(TexteBoxEmission.Text);
            TexteBoxEmission.Text = "";
        }

        private void BouttonClear_Click(object sender, RoutedEventArgs e)
        {
            TexteBoxEmission.Text = "";
            TextBoxReception.Text = "";
        }

        public void SerialPort1_DataReceived(object sender, DataReceivedArgs e)
        {
            for(int i = 0; i < e.Data.Length; i++)
            {
                robot.byteListReceived.Enqueue(e.Data[i]);
            }
            //robot.receivedText += Encoding.UTF8.GetString(e.Data, 0, e.Data.Length);
        }

        private void Test_Click(object sender, RoutedEventArgs e)
        {
            int n = 20;
            byte[] byteListe = new byte[n];
            for(int i=0; i< n; i++)
            {
                byteListe[i] = (byte)(i * 2);
            }
            serialPort1.Write(byteListe, 0, 20);            
        }

        
    }
    public class UartComprotocol
    {

        public byte CalculateChecksum(int msgFunction, int msgPayloadLength, byte[] msgPayload)
        {
            byte checksum = 0xFE;
            checksum = (byte)(checksum ^ (byte)(msgFunction >> 8));
            checksum = (byte)(checksum ^ (byte)(msgFunction & 0x00FF));
            checksum = (byte)(checksum ^ (byte)(msgPayloadLength >> 8));
            checksum = (byte)(checksum ^ (byte)(msgPayloadLength & 0x00FF));
            foreach(byte b in msgPayload)
            {
                checksum ^= b;
            }

            return checksum;

        }
        void UartEncodeAndSendMessage(int msgFunction,int msgPayloadLength, byte[] msgPayload)
        {
            int n = 5+msgPayloadLength+1;
            byte[] byteListe = new byte[n];
            byteListe[0] = 0xFE;
            byteListe[1] = (byte)(msgFunction >> 8);
            byteListe[2] = (byte)(msgFunction & 0x00FF);
            byteListe[3] = (byte)(msgPayloadLength >> 8);
            byteListe[4] = (byte)(msgPayloadLength & 0x00FF);

        }
    }


}



