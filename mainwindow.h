#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "myserver.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void startServer();
    void on_btnSendToClient_clicked();
    void appendLog(const QString &msg);

private:
    Ui::MainWindow *ui;
    MyServer server;   // ✅ Our server instance
};

#endif // MAINWINDOW_H
