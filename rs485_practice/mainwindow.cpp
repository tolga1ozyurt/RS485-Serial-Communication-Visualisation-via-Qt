#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QString>
#include <QLabel>
#include <QTime>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);


    ui->deviceComboBox->addItem("Device1");
    ui->deviceComboBox->addItem("Device2");
    ui->deviceComboBox->addItem("sensor");

    serial = new QSerialPort(this);

    ledState = false;

    const auto infos = QSerialPortInfo::availablePorts();
    for (const QSerialPortInfo &info : infos) {
        ui->portComboBox->addItem(info.portName());
    }

    connect(serial, &QSerialPort::readyRead,this, &MainWindow::on_textEdit_textChanged);

    timer = new QTimer(this);
    timePassed = new QTimer(this);


    connect(timer,&QTimer::timeout,this, &MainWindow::requestSensorData);
   // connect(timePassed,&QTimer::timeout,this,&MainWindow::timeUpdate);

    ui->sensorDataButton->setDisabled(true);
    ui->sendButton->setDisabled(true);

    connect(ui->deviceComboBox,&QComboBox::currentTextChanged,this,[=](const QString &text){
        ui->sensorDataButton->setEnabled(text == "sensor");
    });

    connect(ui->deviceComboBox,&QComboBox::currentTextChanged,this,[=](const QString &text){
        ui->logTextEdit->append(text +" seçildi.");
    });
}

MainWindow::~MainWindow()
{
    if(serial->isOpen())
    {
        serial -> close();
    }

    delete ui;
}

void MainWindow::on_connectButton_clicked()
{

    if(serial ->isOpen())
    {
        serial -> close();
        timePassed->stop();
        ui->sendButton->setDisabled(true);
        ui->sensorDataButton->setDisabled(true);
        ui->connectButton->setText("Bağlan");
        ui->logTextEdit->append("Bağlantı kapatıldı.");
        return;
    }

    serial -> setPortName(ui->portComboBox->currentText());
    serial -> setBaudRate(QSerialPort::Baud9600);
    serial -> setDataBits(QSerialPort::Data8);
    serial -> setParity(QSerialPort::NoParity);
    serial -> setStopBits(QSerialPort::OneStop);
    serial -> setFlowControl(QSerialPort::NoFlowControl);

    if(serial -> open(QIODevice::ReadWrite))
    {
        timePassed->start(1000);
        ui->sendButton->setDisabled(false);
        if(ui->deviceComboBox->currentText()=="sensor")
        ui->sensorDataButton->setDisabled(false);
        ui->sensorDataButton->setText("Get Sensor Data");
        ui->connectButton->setText("Kapat");
        ui->logTextEdit->append(serial->portName() + " portuna bağlanıldı.");
    }else{
        QMessageBox::critical(this,"Hata", "Port açılmadı!");
    }
}


// Format: [STX] + [Slave Adresi] + [Komut] + [Checksum] + [ETX]

// STX (Start of Text): 0x02 (Paket başlangıcı)

// Slave Adresi: 0x01 (Arduino'muzun kimliği)

// Komut: Örneğin 0x10 (LED Yak) veya 0x20 (Durum Bilgisi Gönder)

// Checksum: Adres ve Komutun XOR (^) işlemi (Veri bütünlüğü kontrolü)

// ETX (End of Text): 0x03 (Paket bitişi)




void MainWindow::on_sendButton_clicked()
{
    ui->sendButton->setDisabled(true);
    ui->logTextEdit->append("\n");
    if(!serial->isOpen())
    {
        QMessageBox::warning(this,"Uyarı","Bir port'a bağlan!");
        return;
    }

    QByteArray packet;

    if(ui->deviceComboBox->currentText()=="Device1")
    {
        //ui->logTextEdit->append("Device1 seçildi");
    char stx = 0x02;
    char slave_id = 0x01;
    char command = ledState ? 0x10:0x20;
    char checksum = command ^ slave_id;
    char etx = 0x03;
    char deneme = 0xAA;
    //packet.append(deneme);
    packet.append(stx);
   // packet.append(deneme);
    packet.append(slave_id);
    packet.append(command);
    packet.append(checksum);
    packet.append(etx);
    }else if (ui->deviceComboBox->currentText()=="Device2")
    {
        //ui->logTextEdit->append("Device2 seçildi");
        char stx = 0x02;
        char slave_id = 0x02;
        char command = ledState ? 0x20:0x30;
        char checksum = command ^ slave_id;
        char etx = 0x03;

        //packet.append(deneme);
        packet.append(stx);
        // packet.append(deneme);
        packet.append(slave_id);
        packet.append(command);
        packet.append(checksum);
        packet.append(etx);


    }else if(ui->deviceComboBox->currentText()=="sensor")
    {

        //ui->logTextEdit->append("sensor seçildi");
        char stx = 0x02;
        char slave_id = 0x03;
        char command = ledState ? 0x30:0x40;
        char checksum = command ^ slave_id;
        char etx = 0x03;

        //packet.append(deneme);
        packet.append(stx);
        // packet.append(deneme);
        packet.append(slave_id);
        packet.append(command);
        packet.append(checksum);
        packet.append(etx);
    }

    serial -> write(packet);
    serial -> flush();

    ui ->logTextEdit->append("Giden Komut: " + packet.toHex());
}


void MainWindow::on_textEdit_textChanged()
{
    if(ui->deviceComboBox->currentText() == "sensor" && serial->bytesAvailable() < 17)
    {
        return; // Paketin geri kalanının gelmesini bekle
    }

    QByteArray data = serial->readAll();

    if(ui->deviceComboBox->currentText()=="sensor" && data.size() >= 17 && data.at(0) ==0x02 && data.at(16) == 0x03)
    {
        uint8_t id = static_cast<uint8_t>(data.at(1));
        uint8_t cmd = static_cast<uint8_t>(data.at(2));

        uint8_t acc_x_high = static_cast<uint8_t>(data.at(3));
        uint8_t acc_x_low = static_cast<uint8_t>(data.at(4));
        uint8_t acc_y_high = static_cast<uint8_t>(data.at(5));
        uint8_t acc_y_low = static_cast<uint8_t>(data.at(6));
        uint8_t acc_z_high = static_cast<uint8_t>(data.at(7));
        uint8_t acc_z_low = static_cast<uint8_t>(data.at(8));

        uint8_t gyr_x_high = static_cast<uint8_t>(data.at(9));
        uint8_t gyr_x_low = static_cast<uint8_t>(data.at(10));
        uint8_t gyr_y_high = static_cast<uint8_t>(data.at(11));
        uint8_t gyr_y_low = static_cast<uint8_t>(data.at(12));
        uint8_t gyr_z_high = static_cast<uint8_t>(data.at(13));
        uint8_t gyr_z_low = static_cast<uint8_t>(data.at(14));

        uint8_t checksum = static_cast<uint8_t>(data.at(15));

        if(checksum == (acc_x_high ^ acc_x_low ^ acc_y_high ^ acc_y_low ^ acc_z_high ^ acc_z_low ^ gyr_x_high ^ gyr_x_low ^ gyr_y_high ^ gyr_y_low ^ gyr_z_high ^ gyr_z_low ^ id ^ cmd)){
            int16_t raw_acc_x = (acc_x_high << 8) | acc_x_low;
            int16_t raw_acc_y = (acc_y_high << 8) | acc_y_low;
            int16_t raw_acc_z = (acc_z_high << 8) | acc_z_low;

            int16_t raw_gyr_x = (gyr_x_high << 8) | gyr_x_low;
            int16_t raw_gyr_y = (gyr_y_high << 8) | gyr_y_low;
            int16_t raw_gyr_z = (gyr_z_high << 8) | gyr_z_low;

            float acc_x = raw_acc_x / 100.0f;
            float acc_y = raw_acc_y / 100.0f;
            float acc_z = raw_acc_z / 100.0f;
            float gyro_x = raw_gyr_x / 100.0f;
            float gyro_y = raw_gyr_y / 100.0f;
            float gyro_z = raw_gyr_z / 100.0f;

            ui->logTextEdit->append("X: " + QString::number(acc_x) +" m/s^2");
            ui->logTextEdit->append("Y: " + QString::number(acc_y) +" m/s^2");
            ui->logTextEdit->append("Z: " + QString::number(acc_z) +" m/s^2");

            ui->logTextEdit->append("X: " + QString::number(gyro_x) +" rad/s");
            ui->logTextEdit->append("Y: " + QString::number(gyro_y) +" rad/s");
            ui->logTextEdit->append("Z: " + QString::number(gyro_z) +" rad/s\n");

            ui->xData->setText(QString::number(acc_x) +" m/s^2 " + QString::number(gyro_x) +" rad/s");
            ui->yData->setText(QString::number(acc_y) +" m/s^2 " + QString::number(gyro_y) +" rad/s");
            ui->zData->setText(QString::number(acc_z) +" m/s^2 " + QString::number(gyro_z) +" rad/s");


        }else{
            ui->logTextEdit->append("Hata: Checksum uyuşmazlığı!");
        }

    }else{

    // Ekrana hex formatında yazdır. (Beklenen: 02 AA 03)
        ui->logTextEdit->append("Gelen Cevap: " + data.toHex());
    }
    ui->sendButton->setDisabled(false);
}



void MainWindow::on_sensorDataButton_clicked()
{
    if(!serial->isOpen())
    {
        QMessageBox::warning(this,"Uyarı","Önce bir port'a bağlan!");
        return;
    }

    if(ui->sensorDataButton->text()=="Get Sensor Data")
    {
        ui->sensorDataButton->setText("Stop");
        timer->start(100); //100ms
    }else{
        ui->sensorDataButton->setText("Get Sensor Data");
        timer->stop();
    }




}

void MainWindow::requestSensorData()
{
    if(!serial->isOpen())
    {
        timer->stop();
        return;
    }

    QByteArray packet;
    char stx = 0x02;
    char slave_id = 0x03;
    char command = ledState ? 0x30:0x40;
    char checksum = command ^ slave_id;
    char etx = 0x03;

    //packet.append(deneme);
    packet.append(stx);
    // packet.append(deneme);
    packet.append(slave_id);
    packet.append(command);
    packet.append(checksum);
    packet.append(etx);
    serial->write(packet);
    serial->flush();

}

// void MainWindow::timeUpdate()
// {

//     ui->timeLabel->setText(timePassed.toString("hh:mm:ss"));
// }

