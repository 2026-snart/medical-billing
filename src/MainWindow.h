#pragma once
#include <QMainWindow>
#include <QLineEdit>
#include <QComboBox>
#include <QTableWidget>
#include <QTabWidget>
#include <QPushButton>
#include "Database.h"

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void addServiceRow();
    void addProcedureFromDropdown();
    void removeSelectedServiceRows();
    void recalculateTotal();
    void generateInvoiceClicked();
    void refreshRecordsTable();

private:
    QWidget* buildNewInvoiceTab();
    QWidget* buildRecordsTab();
    QVector<ServiceLine> collectServiceLines();
    void clearForm();
    void applyTheme();

    // Patient form fields
    QLineEdit   *nameEdit, *idEdit, *ageEdit, *contactEdit;
    QComboBox   *genderBox;

    // Procedure quick-add
    QComboBox   *procedureBox;

    // Services table
    QTableWidget *servicesTable;
    QLineEdit    *totalDisplay;

    // Records tab
    QTableWidget *recordsTable;

    QTabWidget *tabs;
};
