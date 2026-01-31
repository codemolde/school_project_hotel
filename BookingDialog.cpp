#include "BookingDialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QFormLayout>

BookingDialog::BookingDialog(int roomNumber, QWidget *parent) : QDialog(parent) {
    setWindowTitle(QString("Book Room %1").arg(roomNumber));
    setMinimumWidth(350);
    setModal(true);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(15);
    mainLayout->setContentsMargins(20, 20, 20, 20);

    QLabel *titleLabel = new QLabel(QString("Enter Customer Details for Room %1").arg(roomNumber));
    titleLabel->setStyleSheet("font-weight: bold; font-size: 14px;");
    mainLayout->addWidget(titleLabel);

    QFormLayout *formLayout = new QFormLayout();
    formLayout->setSpacing(10);

    firstNameEdit = new QLineEdit(this);
    firstNameEdit->setPlaceholderText("Enter first name");
    formLayout->addRow("First Name:", firstNameEdit);

    lastNameEdit = new QLineEdit(this);
    lastNameEdit->setPlaceholderText("Enter last name");
    formLayout->addRow("Last Name:", lastNameEdit);

    mobileEdit = new QLineEdit(this);
    mobileEdit->setPlaceholderText("Enter mobile number");
    formLayout->addRow("Mobile No:", mobileEdit);

    mainLayout->addLayout(formLayout);

    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->setSpacing(10);

    QPushButton *cancelButton = new QPushButton("Cancel", this);
    QPushButton *bookButton = new QPushButton("Confirm Booking", this);
    bookButton->setDefault(true);

    buttonLayout->addStretch();
    buttonLayout->addWidget(cancelButton);
    buttonLayout->addWidget(bookButton);

    mainLayout->addLayout(buttonLayout);

    connect(cancelButton, &QPushButton::clicked, this, &QDialog::reject);
    connect(bookButton, &QPushButton::clicked, this, &QDialog::accept);
}

QString BookingDialog::firstName() const {
    return firstNameEdit->text().trimmed();
}

QString BookingDialog::lastName() const {
    return lastNameEdit->text().trimmed();
}

QString BookingDialog::mobile() const {
    return mobileEdit->text().trimmed();
}
