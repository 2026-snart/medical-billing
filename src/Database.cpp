#include "Database.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QCoreApplication>
#include <QDir>
#include <QDebug>

QSqlDatabase Database::db;

bool Database::open() {
    // Store the .db file next to the executable -> stays with the flash drive
    QString dbPath = QDir(QCoreApplication::applicationDirPath()).filePath("billing.db");

    db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName(dbPath);

    if (!db.open()) {
        qWarning() << "Could not open database:" << db.lastError().text();
        return false;
    }

    QSqlQuery q;
    q.exec("CREATE TABLE IF NOT EXISTS invoices ("
           "id INTEGER PRIMARY KEY AUTOINCREMENT, "
           "patient_name TEXT, "
           "patient_id TEXT, "
           "age TEXT, "
           "gender TEXT, "
           "contact TEXT, "
           "date TEXT, "
           "total REAL)");

    q.exec("CREATE TABLE IF NOT EXISTS invoice_items ("
           "id INTEGER PRIMARY KEY AUTOINCREMENT, "
           "invoice_id INTEGER, "
           "description TEXT, "
           "quantity INTEGER, "
           "unit_price REAL, "
           "FOREIGN KEY(invoice_id) REFERENCES invoices(id))");

    return true;
}

void Database::close() {
    if (db.isOpen()) db.close();
}

int Database::saveInvoice(const QString &patientName,
                           const QString &patientId,
                           const QString &age,
                           const QString &gender,
                           const QString &contact,
                           const QString &date,
                           const QVector<ServiceLine> &services,
                           double total) {
    QSqlQuery q;
    q.prepare("INSERT INTO invoices (patient_name, patient_id, age, gender, contact, date, total) "
              "VALUES (?, ?, ?, ?, ?, ?, ?)");
    q.addBindValue(patientName);
    q.addBindValue(patientId);
    q.addBindValue(age);
    q.addBindValue(gender);
    q.addBindValue(contact);
    q.addBindValue(date);
    q.addBindValue(total);

    if (!q.exec()) {
        qWarning() << "Insert invoice failed:" << q.lastError().text();
        return -1;
    }

    int invoiceId = q.lastInsertId().toInt();

    for (const ServiceLine &s : services) {
        QSqlQuery item;
        item.prepare("INSERT INTO invoice_items (invoice_id, description, quantity, unit_price) "
                     "VALUES (?, ?, ?, ?)");
        item.addBindValue(invoiceId);
        item.addBindValue(s.description);
        item.addBindValue(s.quantity);
        item.addBindValue(s.unitPrice);
        item.exec();
    }

    return invoiceId;
}

QVector<InvoiceRecord> Database::listInvoices() {
    QVector<InvoiceRecord> result;
    QSqlQuery q("SELECT id, patient_name, patient_id, date, total FROM invoices ORDER BY id DESC");
    while (q.next()) {
        InvoiceRecord r;
        r.id          = q.value(0).toInt();
        r.patientName = q.value(1).toString();
        r.patientId   = q.value(2).toString();
        r.date        = q.value(3).toString();
        r.totalAmount = q.value(4).toDouble();
        result.append(r);
    }
    return result;
}
