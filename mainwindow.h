#pragma once

#include <QMainWindow>
#include <QScopedPointer>
#include "student_repository.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

// Main application window handling user interactions
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void onAddUpdateClicked();
    void onDeleteClicked();
    void onClearClicked();

    void onTableSelectionChanged(int currentRow, int currentColumn, int previousRow, int previousColumn);

private:
    void setupTable();
    void refreshTable();
    void loadStudentIntoForm(int rowIndex);
    void clearForm();

    QScopedPointer<Ui::MainWindow> ui;
    StudentRepository m_repository;
};

