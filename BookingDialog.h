#ifndef BOOKINGDIALOG_H
#define BOOKINGDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QPushButton>

class BookingDialog : public QDialog {
    Q_OBJECT

public:
    BookingDialog(int roomNumber, QWidget *parent = nullptr);

    QString firstName() const;
    QString lastName() const;
    QString mobile() const;

private:
    QLineEdit *firstNameEdit;
    QLineEdit *lastNameEdit;
    QLineEdit *mobileEdit;
};

#endif
