#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidget>
#include <QPushButton>
#include "manager.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);

private slots:
    void onBook();
    void onCheckout();
    void onRefresh();
    void onViewDetails();

private:
    void setupUI();
    void refreshTable();

    QTableWidget *table;
    QPushButton *bookButton;
    QPushButton *checkoutButton;
    QPushButton *refreshButton;
    QPushButton *viewDetailsButton;
    HotelManager hotelManager;
};

#endif
