#include "MainWindow.h"
#include "InvoiceGenerator.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QLabel>
#include <QHeaderView>
#include <QMessageBox>
#include <QDate>
#include <QDesktopServices>
#include <QUrl>
#include <QCoreApplication>
#include <QDir>
#include <QGroupBox>
#include <QCheckBox>

// ── Common Nigerian hospital procedures ──────────────────────────
static const QList<QPair<QString,double>> PROCEDURES = {
    {"-- Select a Procedure --",            0.00},
    {"Consultation (General)",           3000.00},
    {"Consultation (Specialist)",        7500.00},
    {"Blood Test – Full Blood Count",    2500.00},
    {"Blood Test – Blood Sugar",         1500.00},
    {"Malaria Test (RDT)",               1200.00},
    {"Typhoid Test (Widal)",             1500.00},
    {"HIV Screening",                    2000.00},
    {"Hepatitis B Screening",            2500.00},
    {"Urinalysis",                       1000.00},
    {"Pregnancy Test",                    800.00},
    {"Blood Pressure Check",              500.00},
    {"ECG / Electrocardiogram",          5000.00},
    {"X-Ray (Chest)",                    6000.00},
    {"Ultrasound Scan (Abdomen)",        8000.00},
    {"Ultrasound Scan (Obstetric)",      7500.00},
    {"IV Drip / Infusion",               3500.00},
    {"Wound Dressing",                   1500.00},
    {"Injection (Administration)",        500.00},
    {"Vaccination",                      2500.00},
    {"Physiotherapy Session",            5000.00},
    {"Dental Extraction",                6000.00},
    {"Eye Examination",                  4000.00},
    {"Appendectomy",                   150000.00},
    {"Caesarean Section (C-Section)",  250000.00},
    {"Hernia Repair",                  120000.00},
    {"Tonsillectomy",                   80000.00},
    {"Fracture Reduction & Casting",    35000.00},
    {"Admission (Per Day)",             15000.00},
    {"ICU Admission (Per Day)",         50000.00},
};

// ── Theme / Stylesheet ───────────────────────────────────────────
void MainWindow::applyTheme() {
    setStyleSheet(R"(
        QMainWindow, QWidget {
            background-color: #f0f4f8;
            color: #2d3748;
            font-family: Arial;
            font-size: 13px;
        }
        QTabWidget::pane {
            border: none;
            background: #f0f4f8;
        }
        QTabBar::tab {
            background: #cbd5e0;
            color: #2d3748;
            padding: 8px 22px;
            border-top-left-radius: 6px;
            border-top-right-radius: 6px;
            margin-right: 2px;
            font-weight: bold;
        }
        QTabBar::tab:selected {
            background: #1a73a7;
            color: white;
        }
        QGroupBox {
            border: 1.5px solid #bee3f8;
            border-radius: 8px;
            margin-top: 10px;
            padding: 8px;
            background: white;
        }
        QGroupBox::title {
            subcontrol-origin: margin;
            left: 10px;
            color: #1a73a7;
            font-weight: bold;
        }
        QLineEdit, QComboBox {
            background: white;
            border: 1.5px solid #bee3f8;
            border-radius: 5px;
            padding: 5px 8px;
            color: #2d3748;
        }
        QLineEdit:focus, QComboBox:focus {
            border-color: #1a73a7;
        }
        QLineEdit[readOnly="true"] {
            background: #ebf8ff;
            font-weight: bold;
            color: #1a73a7;
        }
        QTableWidget {
            background: white;
            border: 1.5px solid #bee3f8;
            border-radius: 6px;
            gridline-color: #e2e8f0;
        }
        QHeaderView::section {
            background: #1a73a7;
            color: white;
            padding: 6px;
            font-weight: bold;
            border: none;
        }
        QTableWidget::item:selected {
            background: #bee3f8;
            color: #1a3a57;
        }
        QPushButton {
            background: #1a73a7;
            color: white;
            border: none;
            border-radius: 6px;
            padding: 7px 18px;
            font-weight: bold;
        }
        QPushButton:hover {
            background: #1558a0;
        }
        QPushButton:pressed {
            background: #0e3f7a;
        }
        QPushButton#dangerBtn {
            background: #e53e3e;
        }
        QPushButton#dangerBtn:hover {
            background: #c53030;
        }
        QPushButton#generateBtn {
            background: #16a085;
            padding: 9px 24px;
            font-size: 14px;
        }
        QPushButton#generateBtn:hover {
            background: #0e8a73;
        }
        QLabel#totalLabel {
            color: #1a73a7;
            font-weight: bold;
            font-size: 15px;
        }
    )");
}

// ── Constructor ──────────────────────────────────────────────────
MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    setWindowTitle("Medical Billing System");
    setMinimumSize(860, 640);
    applyTheme();

    tabs = new QTabWidget(this);
    tabs->addTab(buildNewInvoiceTab(), "🧾  New Patient / Invoice");
    tabs->addTab(buildRecordsTab(),    "📋  Patient Records");
    setCentralWidget(tabs);

    refreshRecordsTable();
}

// ── New Invoice Tab ──────────────────────────────────────────────
QWidget* MainWindow::buildNewInvoiceTab() {
    QWidget *page = new QWidget;
    QVBoxLayout *mainLayout = new QVBoxLayout(page);
    mainLayout->setSpacing(12);

    // Patient info group
    QGroupBox *patientGroup = new QGroupBox("Patient Information");
    QFormLayout *form = new QFormLayout(patientGroup);
    form->setSpacing(8);

    nameEdit    = new QLineEdit;  nameEdit->setPlaceholderText("Full name");
    idEdit      = new QLineEdit;  idEdit->setPlaceholderText("e.g. PAT-001");
    ageEdit     = new QLineEdit;  ageEdit->setPlaceholderText("e.g. 35");
    contactEdit = new QLineEdit;  contactEdit->setPlaceholderText("Phone number");
    genderBox   = new QComboBox;
    genderBox->addItems({"Male", "Female", "Other"});

    form->addRow("Patient Name:", nameEdit);
    form->addRow("Patient ID:",   idEdit);
    form->addRow("Age:",          ageEdit);
    form->addRow("Gender:",       genderBox);
    form->addRow("Contact:",      contactEdit);
    mainLayout->addWidget(patientGroup);

    // Procedure quick-add group
    QGroupBox *procGroup = new QGroupBox("Quick-Add Procedure");
    QHBoxLayout *procLayout = new QHBoxLayout(procGroup);
    procedureBox = new QComboBox;
    procedureBox->setMinimumWidth(340);
    for (const auto &p : PROCEDURES)
        procedureBox->addItem(p.first);

    QPushButton *addProcBtn = new QPushButton("＋ Add to List");
    procLayout->addWidget(new QLabel("Procedure:"));
    procLayout->addWidget(procedureBox, 1);
    procLayout->addWidget(addProcBtn);
    mainLayout->addWidget(procGroup);

    connect(addProcBtn, &QPushButton::clicked, this, &MainWindow::addProcedureFromDropdown);

    // Services table group
    QGroupBox *servGroup = new QGroupBox("Services / Procedures");
    QVBoxLayout *servLayout = new QVBoxLayout(servGroup);

    servicesTable = new QTableWidget(0, 3);
    servicesTable->setHorizontalHeaderLabels({"Service / Procedure", "Qty", "Unit Price (₦)"});
    servicesTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    servicesTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    servicesTable->setSelectionMode(QAbstractItemView::MultiSelection);
    servLayout->addWidget(servicesTable);

    QHBoxLayout *rowBtns = new QHBoxLayout;
    QPushButton *addRowBtn    = new QPushButton("＋ Add Empty Row");
    QPushButton *removeRowBtn = new QPushButton("🗑  Remove Selected");
    removeRowBtn->setObjectName("dangerBtn");
    rowBtns->addWidget(addRowBtn);
    rowBtns->addWidget(removeRowBtn);
    rowBtns->addStretch();
    servLayout->addLayout(rowBtns);
    mainLayout->addWidget(servGroup);

    connect(addRowBtn,    &QPushButton::clicked, this, &MainWindow::addServiceRow);
    connect(removeRowBtn, &QPushButton::clicked, this, &MainWindow::removeSelectedServiceRows);
    connect(servicesTable, &QTableWidget::cellChanged, this, &MainWindow::recalculateTotal);

    // Total + Generate row
    QHBoxLayout *bottomLayout = new QHBoxLayout;
    QLabel *totalLbl = new QLabel("Total Due:");
    totalLbl->setObjectName("totalLabel");
    totalDisplay = new QLineEdit("0.00");
    totalDisplay->setReadOnly(true);
    totalDisplay->setMaximumWidth(180);
    totalDisplay->setAlignment(Qt::AlignRight | Qt::AlignVCenter);

    QPushButton *generateBtn = new QPushButton("🖨  Generate Invoice");
    generateBtn->setObjectName("generateBtn");

    bottomLayout->addWidget(totalLbl);
    bottomLayout->addWidget(new QLabel("₦"));
    bottomLayout->addWidget(totalDisplay);
    bottomLayout->addStretch();
    bottomLayout->addWidget(generateBtn);
    mainLayout->addLayout(bottomLayout);

    connect(generateBtn, &QPushButton::clicked, this, &MainWindow::generateInvoiceClicked);

    addServiceRow(); // start with one blank row
    return page;
}

// ── Records Tab ──────────────────────────────────────────────────
QWidget* MainWindow::buildRecordsTab() {
    QWidget *page = new QWidget;
    QVBoxLayout *layout = new QVBoxLayout(page);

    QGroupBox *group = new QGroupBox("All Patient Invoices");
    QVBoxLayout *grpLayout = new QVBoxLayout(group);

    recordsTable = new QTableWidget(0, 5);
    recordsTable->setHorizontalHeaderLabels({"Invoice ID", "Patient Name", "Patient ID", "Date", "Total (₦)"});
    recordsTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    recordsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    recordsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    grpLayout->addWidget(recordsTable);

    QPushButton *refreshBtn = new QPushButton("🔄  Refresh");
    connect(refreshBtn, &QPushButton::clicked, this, &MainWindow::refreshRecordsTable);
    grpLayout->addWidget(refreshBtn, 0, Qt::AlignRight);

    layout->addWidget(group);
    return page;
}

// ── Add blank service row ─────────────────────────────────────────
void MainWindow::addServiceRow() {
    int row = servicesTable->rowCount();
    servicesTable->insertRow(row);
    servicesTable->setItem(row, 0, new QTableWidgetItem(""));
    servicesTable->setItem(row, 1, new QTableWidgetItem("1"));
    servicesTable->setItem(row, 2, new QTableWidgetItem("0.00"));
}

// ── Add procedure from dropdown ───────────────────────────────────
void MainWindow::addProcedureFromDropdown() {
    int idx = procedureBox->currentIndex();
    if (idx <= 0) return; // "-- Select --" guard

    const auto &proc = PROCEDURES[idx];
    int row = servicesTable->rowCount();
    servicesTable->insertRow(row);
    servicesTable->setItem(row, 0, new QTableWidgetItem(proc.first));
    servicesTable->setItem(row, 1, new QTableWidgetItem("1"));
    servicesTable->setItem(row, 2, new QTableWidgetItem(QString::number(proc.second, 'f', 2)));

    procedureBox->setCurrentIndex(0); // reset dropdown
    recalculateTotal();
}

// ── Remove selected rows (supports multi-select) ──────────────────
void MainWindow::removeSelectedServiceRows() {
    QList<int> rows;
    for (QTableWidgetItem *item : servicesTable->selectedItems()) {
        if (!rows.contains(item->row()))
            rows.append(item->row());
    }
    // Remove from bottom up so indices don't shift
    std::sort(rows.begin(), rows.end(), std::greater<int>());
    for (int r : rows)
        servicesTable->removeRow(r);
    recalculateTotal();
}

// ── Collect non-empty service lines ──────────────────────────────
QVector<ServiceLine> MainWindow::collectServiceLines() {
    QVector<ServiceLine> lines;
    for (int row = 0; row < servicesTable->rowCount(); ++row) {
        auto *descItem  = servicesTable->item(row, 0);
        auto *qtyItem   = servicesTable->item(row, 1);
        auto *priceItem = servicesTable->item(row, 2);

        QString desc = descItem ? descItem->text().trimmed() : "";
        if (desc.isEmpty()) continue;

        int qty      = qtyItem  ? qtyItem->text().toInt()    : 1;
        double price = priceItem ? priceItem->text().toDouble() : 0.0;
        if (qty <= 0) qty = 1;

        lines.append({desc, qty, price});
    }
    return lines;
}

// ── Recalculate total ─────────────────────────────────────────────
void MainWindow::recalculateTotal() {
    double total = 0.0;
    for (const ServiceLine &s : collectServiceLines())
        total += s.total();
    totalDisplay->setText(QString::number(total, 'f', 2));
}

// ── Generate invoice ─────────────────────────────────────────────
void MainWindow::generateInvoiceClicked() {
    if (nameEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Missing Info", "Please enter the patient's name.");
        return;
    }
    QVector<ServiceLine> services = collectServiceLines();
    if (services.isEmpty()) {
        QMessageBox::warning(this, "Missing Info", "Please add at least one service.");
        return;
    }

    double total = 0.0;
    for (const ServiceLine &s : services) total += s.total();

    QString date = QDate::currentDate().toString("yyyy-MM-dd");

    int invoiceId = Database::saveInvoice(nameEdit->text(), idEdit->text(),
                                           ageEdit->text(), genderBox->currentText(),
                                           contactEdit->text(), date, services, total);
    if (invoiceId == -1) {
        QMessageBox::critical(this, "Error", "Could not save invoice to the database.");
        return;
    }

    QString outputFolder = QDir(QCoreApplication::applicationDirPath()).filePath("Invoices");
    QString filePath = InvoiceGenerator::generate(nameEdit->text(), idEdit->text(),
                                                    ageEdit->text(), genderBox->currentText(),
                                                    contactEdit->text(), date, services, total,
                                                    outputFolder);
    if (filePath.isEmpty()) {
        QMessageBox::critical(this, "Error", "Could not write the invoice file.");
        return;
    }

    QMessageBox::information(this, "✅ Invoice Generated",
        "Invoice saved to:\n" + filePath +
        "\n\nIt will open in your browser.\n"
        "Use  File → Print → Save as PDF  to download a PDF copy.");

    QDesktopServices::openUrl(QUrl::fromLocalFile(filePath));
    clearForm();
    refreshRecordsTable();
}

// ── Clear form ────────────────────────────────────────────────────
void MainWindow::clearForm() {
    nameEdit->clear(); idEdit->clear(); ageEdit->clear(); contactEdit->clear();
    genderBox->setCurrentIndex(0);
    procedureBox->setCurrentIndex(0);
    servicesTable->setRowCount(0);
    addServiceRow();
    totalDisplay->setText("0.00");
}

// ── Refresh records table ─────────────────────────────────────────
void MainWindow::refreshRecordsTable() {
    QVector<InvoiceRecord> records = Database::listInvoices();
    recordsTable->setRowCount(records.size());
    for (int i = 0; i < records.size(); ++i) {
        const InvoiceRecord &r = records[i];
        recordsTable->setItem(i, 0, new QTableWidgetItem(QString::number(r.id)));
        recordsTable->setItem(i, 1, new QTableWidgetItem(r.patientName));
        recordsTable->setItem(i, 2, new QTableWidgetItem(r.patientId));
        recordsTable->setItem(i, 3, new QTableWidgetItem(r.date));
        recordsTable->setItem(i, 4, new QTableWidgetItem(QString::number(r.totalAmount, 'f', 2)));
    }
}
