#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <limits>

#include <QHeaderView>
#include <QIntValidator>
#include <QMessageBox>
#include <QTableWidgetItem>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    setupTable();

    ui->lineId->setValidator(new QIntValidator(0, std::numeric_limits<int>::max(), this));
    ui->lineAge->setValidator(new QIntValidator(0, std::numeric_limits<int>::max(), this));

    connect(ui->btnAddUpdate, &QPushButton::clicked, this, &MainWindow::onAddUpdateClicked);
    connect(ui->btnDelete, &QPushButton::clicked, this, &MainWindow::onDeleteClicked);
    connect(ui->btnClear, &QPushButton::clicked, this, &MainWindow::onClearClicked);
    connect(ui->tableStudents, &QTableWidget::currentCellChanged, this, &MainWindow::onTableSelectionChanged);

    m_repository.load();
    refreshTable();
}

MainWindow::~MainWindow() = default;

void MainWindow::setupTable()
{
    ui->tableStudents->setColumnCount(4);
    ui->tableStudents->setHorizontalHeaderLabels({"ID", "Name", "Age", "Course"});
    ui->tableStudents->horizontalHeader()->setStretchLastSection(true);
    ui->tableStudents->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableStudents->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableStudents->setEditTriggers(QAbstractItemView::NoEditTriggers);
}

void MainWindow::refreshTable()
{
    ui->tableStudents->setRowCount(0);

    const QVector<Student> &students = m_repository.all();
    ui->tableStudents->setRowCount(students.size());

    for (int i = 0; i < students.size(); ++i)
    {
        const Student &student = students.at(i);
        ui->tableStudents->setItem(i, 0, new QTableWidgetItem(QString::number(student.id)));
        ui->tableStudents->setItem(i, 1, new QTableWidgetItem(student.name));
        ui->tableStudents->setItem(i, 2, new QTableWidgetItem(QString::number(student.age)));
        ui->tableStudents->setItem(i, 3, new QTableWidgetItem(student.course));
    }

    ui->tableStudents->clearSelection();
}

void MainWindow::loadStudentIntoForm(int rowIndex)
{
    const QVector<Student> &students = m_repository.all();
    if (rowIndex < 0 || rowIndex >= students.size())
    {
        return;
    }

    const Student &student = students.at(rowIndex);
    ui->lineId->setText(QString::number(student.id));
    ui->lineName->setText(student.name);
    ui->lineAge->setText(QString::number(student.age));
    ui->lineCourse->setText(student.course);
}

void MainWindow::clearForm()
{
    ui->lineId->clear();
    ui->lineName->clear();
    ui->lineAge->clear();
    ui->lineCourse->clear();
}

void MainWindow::onAddUpdateClicked()
{
    const QString idText = ui->lineId->text().trimmed();
    const QString nameText = ui->lineName->text().trimmed();
    const QString ageText = ui->lineAge->text().trimmed();
    const QString courseText = ui->lineCourse->text().trimmed();

    if (idText.isEmpty() || nameText.isEmpty() || ageText.isEmpty() || courseText.isEmpty())
    {
        QMessageBox::warning(this, tr("Validation"), tr("All fields are required."));
        return;
    }

    bool okId = false;
    bool okAge = false;
    const int id = idText.toInt(&okId);
    const int age = ageText.toInt(&okAge);

    if (!okId || !okAge)
    {
        QMessageBox::warning(this, tr("Validation"), tr("ID and Age must be valid numbers."));
        return;
    }

    const Student student(id, nameText, age, courseText);
    m_repository.addOrUpdate(student);
    m_repository.save();
    refreshTable();
    clearForm();
}

void MainWindow::onDeleteClicked()
{
    const int row = ui->tableStudents->currentRow();
    if (row < 0)
    {
        QMessageBox::information(this, tr("Delete Student"), tr("Please select a student to delete."));
        return;
    }

    QTableWidgetItem *idItem = ui->tableStudents->item(row, 0);
    if (idItem == nullptr)
    {
        return;
    }

    bool ok = false;
    const int id = idItem->text().toInt(&ok);
    if (!ok)
    {
        QMessageBox::warning(this, tr("Delete Student"), tr("Invalid student ID."));
        return;
    }

    if (m_repository.removeById(id))
    {
        m_repository.save();
        refreshTable();
        clearForm();
    }
}

void MainWindow::onClearClicked()
{
    clearForm();
    ui->tableStudents->clearSelection();
}

void MainWindow::onTableSelectionChanged(int currentRow, int /*currentColumn*/, int /*previousRow*/, int /*previousColumn*/)
{
    if (currentRow >= 0)
    {
        loadStudentIntoForm(currentRow);
    }
}
