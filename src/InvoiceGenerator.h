#pragma once
#include <QString>
#include <QVector>
#include "Database.h"

class InvoiceGenerator {
public:
    // Builds a printable HTML invoice and saves it to outputFolder.
    // Returns the full file path on success, empty string on failure.
    static QString generate(const QString &patientName,
                             const QString &patientId,
                             const QString &age,
                             const QString &gender,
                             const QString &contact,
                             const QString &date,
                             const QVector<ServiceLine> &services,
                             double total,
                             const QString &outputFolder);
};
