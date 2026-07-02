#include "InvoiceGenerator.h"
#include <QFile>
#include <QTextStream>
#include <QDir>

QString InvoiceGenerator::generate(const QString &patientName,
                                    const QString &patientId,
                                    const QString &age,
                                    const QString &gender,
                                    const QString &contact,
                                    const QString &date,
                                    const QVector<ServiceLine> &services,
                                    double total,
                                    const QString &outputFolder) {
    QDir dir(outputFolder);
    if (!dir.exists()) dir.mkpath(".");

    QString fileName = QString("Invoice_%1_%2.html")
                           .arg(patientId.isEmpty() ? "NA" : patientId)
                           .arg(date);
    fileName.replace(" ","_").replace("/","-").replace(":","-");
    QString filePath = dir.filePath(fileName);

    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
        return QString();

    QTextStream o(&file);

    // ── <head> ────────────────────────────────────────────────────
    o << "<!DOCTYPE html><html lang='en'><head><meta charset='utf-8'>";
    o << "<title>Invoice - " << patientName << "</title>";
    o << "<style>";
    o << "* { box-sizing:border-box; margin:0; padding:0; }";
    o << "body { font-family:Arial,sans-serif; background:#f0f4f8; color:#2d3748; padding:40px; }";
    o << ".card { background:white; max-width:780px; margin:0 auto; border-radius:12px; box-shadow:0 4px 24px rgba(0,0,0,.10); overflow:hidden; }";
    o << ".header { background:linear-gradient(135deg,#1a73a7 0%,#16a085 100%); color:white; padding:32px 40px 24px; display:flex; justify-content:space-between; align-items:flex-start; }";
    o << ".header h1 { font-size:26px; letter-spacing:1px; }";
    o << ".header p  { font-size:13px; opacity:.85; margin-top:4px; }";
    o << ".badge { background:rgba(255,255,255,.22); border:2px solid rgba(255,255,255,.5); border-radius:8px; padding:10px 20px; text-align:center; }";
    o << ".badge .num { font-size:20px; font-weight:bold; }";
    o << ".badge .lbl { font-size:11px; opacity:.8; }";
    o << ".body { padding:32px 40px; }";
    o << ".info-grid { display:grid; grid-template-columns:1fr 1fr; gap:10px 30px; background:#ebf8ff; border-radius:8px; padding:18px 22px; margin-bottom:28px; border-left:4px solid #1a73a7; }";
    o << ".info-grid p { font-size:13px; }";
    o << ".info-grid span { font-weight:bold; color:#1a73a7; }";
    o << "table { width:100%; border-collapse:collapse; margin-bottom:20px; font-size:13px; }";
    o << "thead tr { background:#1a73a7; color:white; }";
    o << "thead th { padding:11px 14px; text-align:left; }";
    o << "tbody tr:nth-child(even) { background:#f7fafc; }";
    o << "tbody tr:hover { background:#ebf8ff; }";
    o << "tbody td { padding:10px 14px; border-bottom:1px solid #e2e8f0; }";
    o << ".tr { text-align:right; }";
    o << ".total-box { background:linear-gradient(135deg,#1a73a7,#16a085); color:white; border-radius:8px; padding:16px 22px; text-align:right; font-size:20px; font-weight:bold; margin-bottom:28px; }";
    o << ".actions { display:flex; gap:14px; justify-content:center; padding-bottom:8px; }";
    o << ".btn { padding:12px 30px; border:none; border-radius:8px; font-size:15px; font-weight:bold; cursor:pointer; }";
    o << ".btn-print { background:#1a73a7; color:white; }";
    o << ".btn-print:hover { background:#1558a0; }";
    o << ".btn-save  { background:#16a085; color:white; }";
    o << ".btn-save:hover  { background:#0e8a73; }";
    o << ".footer { background:#f7fafc; border-top:1px solid #e2e8f0; text-align:center; padding:14px; font-size:12px; color:#718096; }";
    o << "@media print { body{background:white;padding:0;} .card{box-shadow:none;} .actions{display:none;} }";
    o << "</style></head><body>";

    // ── Card ──────────────────────────────────────────────────────
    o << "<div class='card'>";

    // Header
    o << "<div class='header'>";
    o << "<div><h1>&#x2695; Medical Invoice</h1><p>Date: " << date << "</p></div>";
    o << "<div class='badge'><div class='lbl'>INVOICE</div>";
    o << "<div class='num'>" << QString(date).replace("-","") << "</div></div>";
    o << "</div>";

    // Body
    o << "<div class='body'>";

    // Patient info grid
    o << "<div class='info-grid'>";
    o << "<p><span>Patient Name:</span> " << patientName << "</p>";
    o << "<p><span>Patient ID:</span> "   << patientId   << "</p>";
    o << "<p><span>Age:</span> "          << age         << "</p>";
    o << "<p><span>Gender:</span> "       << gender      << "</p>";
    o << "<p><span>Contact:</span> "      << contact     << "</p>";
    o << "<p><span>Date:</span> "         << date        << "</p>";
    o << "</div>";

    // Services table
    o << "<table><thead><tr>";
    o << "<th>Service / Procedure</th>";
    o << "<th class='tr'>Qty</th>";
    o << "<th class='tr'>Unit Price (&#8358;)</th>";
    o << "<th class='tr'>Subtotal (&#8358;)</th>";
    o << "</tr></thead><tbody>";

    for (const ServiceLine &s : services) {
        o << "<tr>";
        o << "<td>" << s.description << "</td>";
        o << "<td class='tr'>" << s.quantity << "</td>";
        o << "<td class='tr'>&#8358;" << QString::number(s.unitPrice,'f',2) << "</td>";
        o << "<td class='tr'>&#8358;" << QString::number(s.total(),'f',2)   << "</td>";
        o << "</tr>";
    }
    o << "</tbody></table>";

    // Total
    o << "<div class='total-box'>Total Amount Due: &#8358;"
      << QString::number(total,'f',2) << "</div>";

    // Action buttons — onclick uses single quotes to avoid any C++ string conflict
    o << "<div class='actions'>";
    o << "<button class='btn btn-print' onclick='window.print()'>&#128438; Print Invoice</button>";
    o << "<button class='btn btn-save'  onclick='window.print()'>&#128190; Save as PDF</button>";
    o << "</div>";

    o << "</div>"; // .body

    // Footer
    o << "<div class='footer'>Generated by Medical Billing System &nbsp;|&nbsp; " << date << "</div>";

    o << "</div></body></html>"; // .card

    file.close();
    return filePath;
}
