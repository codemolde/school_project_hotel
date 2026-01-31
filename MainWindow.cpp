#include "MainWindow.h"
#include "BookingDialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    setWindowTitle("Hotel Management System");
    setMinimumSize(800, 500);
    resize(900, 600);

    hotelManager.loadRooms();
    setupUI();
    refreshTable();
}

void MainWindow::setupUI() {
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(15);

    table = new QTableWidget(this);
    table->setColumnCount(4);
    table->setHorizontalHeaderLabels({"Room Number", "Room Type", "Price per Night", "Status"});
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->horizontalHeader()->setStretchLastSection(true);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setAlternatingRowColors(true);
    table->verticalHeader()->setVisible(false);
    mainLayout->addWidget(table);

    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->setSpacing(15);

    bookButton = new QPushButton("Book Room", this);
    checkoutButton = new QPushButton("Checkout Room", this);
    viewDetailsButton = new QPushButton("View Details", this);
    refreshButton = new QPushButton("Refresh", this);

    bookButton->setMinimumHeight(40);
    checkoutButton->setMinimumHeight(40);
    viewDetailsButton->setMinimumHeight(40);
    refreshButton->setMinimumHeight(40);

    buttonLayout->addWidget(bookButton);
    buttonLayout->addWidget(checkoutButton);
    buttonLayout->addWidget(viewDetailsButton);
    buttonLayout->addWidget(refreshButton);

    mainLayout->addLayout(buttonLayout);

    connect(bookButton, &QPushButton::clicked, this, &MainWindow::onBook);
    connect(checkoutButton, &QPushButton::clicked, this, &MainWindow::onCheckout);
    connect(viewDetailsButton, &QPushButton::clicked, this, &MainWindow::onViewDetails);
    connect(refreshButton, &QPushButton::clicked, this, &MainWindow::onRefresh);
}

void MainWindow::refreshTable() {
    table->setRowCount(0);
    table->setRowCount(hotelManager.rooms.size());

    for (int i = 0; i < hotelManager.rooms.size(); ++i) {
        const Room &room = hotelManager.rooms[i];

        QTableWidgetItem *numberItem = new QTableWidgetItem(QString::number(room.number));
        QTableWidgetItem *typeItem = new QTableWidgetItem(room.type);
        QTableWidgetItem *priceItem = new QTableWidgetItem(QString("$%1").arg(room.price, 0, 'f', 2));
        QTableWidgetItem *statusItem = new QTableWidgetItem(room.booked ? "Booked" : "Available");

        numberItem->setTextAlignment(Qt::AlignCenter);
        typeItem->setTextAlignment(Qt::AlignCenter);
        priceItem->setTextAlignment(Qt::AlignCenter);
        statusItem->setTextAlignment(Qt::AlignCenter);

        if (room.booked) {
            statusItem->setForeground(QBrush(QColor(200, 80, 80)));
        } else {
            statusItem->setForeground(QBrush(QColor(80, 160, 80)));
        }

        table->setItem(i, 0, numberItem);
        table->setItem(i, 1, typeItem);
        table->setItem(i, 2, priceItem);
        table->setItem(i, 3, statusItem);
    }
}

void MainWindow::onBook() {
    int row = table->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "No Selection", "Please select a room to book.");
        return;
    }

    if (hotelManager.rooms[row].booked) {
        QMessageBox::warning(this, "Cannot Book", "This room is already booked.");
        return;
    }

    BookingDialog dialog(hotelManager.rooms[row].number, this);
    if (dialog.exec() == QDialog::Accepted) {
        QString firstName = dialog.firstName();
        QString lastName = dialog.lastName();
        QString mobile = dialog.mobile();

        if (firstName.isEmpty() || lastName.isEmpty()) {
            QMessageBox::warning(this, "Missing Details", "Please enter first name and last name.");
            return;
        }

        hotelManager.bookRoom(row, firstName, lastName, mobile);
        hotelManager.saveRooms();
        refreshTable();
        table->selectRow(row);
    }
}

void MainWindow::onCheckout() {
    int row = table->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "No Selection", "Please select a room to checkout.");
        return;
    }

    if (!hotelManager.checkoutRoom(row)) {
        QMessageBox::warning(this, "Cannot Checkout", "This room is already available.");
        return;
    }

    hotelManager.saveRooms();
    refreshTable();
    table->selectRow(row);
}

void MainWindow::onViewDetails() {
    int row = table->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "No Selection", "Please select a room to view details.");
        return;
    }

    const Room &room = hotelManager.rooms[row];

    QString details = QString(
        "Room Number: %1\n"
        "Room Type: %2\n"
        "Price per Night: $%3\n"
        "Status: %4\n"
    ).arg(room.number)
     .arg(room.type)
     .arg(room.price, 0, 'f', 2)
     .arg(room.booked ? "Booked" : "Available");

    if (room.booked) {
        details += QString(
            "\n--- Customer Details ---\n"
            "Name: %1 %2\n"
            "Mobile: %3"
        ).arg(room.firstName)
         .arg(room.lastName)
         .arg(room.mobile.isEmpty() ? "N/A" : room.mobile);
    }

    QMessageBox::information(this, "Room Details", details);
}

void MainWindow::onRefresh() {
    refreshTable();
}
