#pragma once
#include <QString>
#include <QSqlDatabase>
#include <QVector>
#include <QVariant>

// One service/procedure line on an invoice
struct ServiceLine {
    QString description;
    int     quantity;
    double  unitPrice;
    double total() const { return quantity * unitPrice; }
};

// A saved invoice record (for the "Patient Records" tab)
struct InvoiceRecord {
    int     id;
    QString patientName;
    QString patientId;
    QString date;
    double  totalAmount;
};

class Database {
public:
    // Opens (or creates) billing.db in the same folder as the .exe
    static bool open();
    static void close();

    // Returns the new invoice's row id, or -1 on failure
    static int saveInvoice(const QString &patientName,
                            const QString &patientId,
                            const QString &age,
                            const QString &gender,
                            const QString &contact,
                            const QString &date,
                            const QVector<ServiceLine> &services,
                            double total);

    static QVector<InvoiceRecord> listInvoices();

private:
    static QSqlDatabase db;
};
