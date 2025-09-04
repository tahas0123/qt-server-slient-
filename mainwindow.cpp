#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    connect(ui->btnStartServer, &QPushButton::clicked,
            this, &MainWindow::startServer);

    connect(ui->btnSendToClient, &QPushButton::clicked,
            this, &MainWindow::on_btnSendToClient_clicked);

    connect(&server, &MyServer::logMessage,
            this, &MainWindow::appendLog);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::startServer()
{
    server.startServer(1234);
}

void MainWindow::on_btnSendToClient_clicked()
{
    QString msg = ui->lineServerMsg->text().trimmed();
    if (!msg.isEmpty())

        server.sendMessageToClients(msg, nullptr);
}

void MainWindow::appendLog(const QString &msg)
{
    ui->textLog->append(msg);

}
