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
using ExtendedSerialPort_NS;


namespace RobotInterface
{
    /// <summary>
    /// Interaction logic for MainWindow.xaml
    /// </summary>
    public partial class MainWindow : Window
    {
        ExtendedSerialPort serialPort1;
        

        public MainWindow()
        {
            InitializeComponent();
            serialPort1 = new ExtendedSerialPort("COM8", 115200, Parity.None, 8, StopBits.One);
            //serialPort1.Open();
            //serialPort1 = new ReliableSerialPort("COM8", 115200, Parity.None, 8, StopBits.One);
            serialPort1.DataReceived += SerialPort1_DataReceived;
            serialPort1.Open();
        }


        private void BouttonEnvoyer_Click(object sender, RoutedEventArgs e)
        {
            //Sendmesage();
            //TextBoxReception.Text = TextBoxReception.Text + '\n';
            SendSerialmessage();
            if (VarBoutton.Variable.boutonclor == 0) {
                VarBoutton.Variable.boutonclor = 1;
                BouttonEnvoyer.Background = Brushes.RoyalBlue;
            }
            else {
                if (VarBoutton.Variable.boutonclor == 1) {
                    VarBoutton.Variable.boutonclor = 0;
                    BouttonEnvoyer.Background = Brushes.Beige;
                }
            }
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
        /*public void ReadSerialmessage()
        {
            if(serialPort1.ReadLine() != "")
            {
                TextBoxReception.Text = TextBoxReception.Text + "Recu: " + serialPort1.ReadLine() + "\n";
            }

        }*/
        public void SerialPort1_DataReceived(object sender, DataReceivedArgs e)
        {
            TextBoxReception.Text += Encoding.UTF8.GetString(e.Data, 0, e.Data.Length);
        }



    }

    public class VarBoutton
    {
        public struct Variable
        {
            public static int boutonclor = 0;
        }
    }
    

}

