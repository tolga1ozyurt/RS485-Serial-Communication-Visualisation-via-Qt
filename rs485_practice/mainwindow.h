#ifndef MAINWINDOW_H
#define MAINWINDOW_H


#include <QMainWindow>
#include <QSerialPort>      // Seri port sınıfı
#include <QSerialPortInfo>  // Sistemdeki portları listelemek için
#include <QTimer>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();


private slots:
        void on_connectButton_clicked();

        void on_sendButton_clicked();

        void on_textEdit_textChanged();

        void on_sensorDataButton_clicked();

        void requestSensorData(); //timer bağlı fonksiyon

 //       void timeUpdate();

    private:
    Ui::MainWindow *ui;
    QSerialPort *serial;
    bool ledState;
    QTimer *timer, *timePassed;


};
#endif // MAINWINDOW_H
