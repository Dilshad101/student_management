#pragma once

#include <optional>
#include <QVector>
#include "student.h"

// Manages storage and retrieval of Student records using a simple text file
class StudentRepository
{
public:
    explicit StudentRepository(QString filename = "students.txt");

    [[nodiscard]] const QVector<Student> &all() const;
    void addOrUpdate(const Student &student);
    bool removeById(int id);
    [[nodiscard]] std::optional<Student> findById(int id) const;
    void clear();

    bool load();
    bool save() const;

private:
    QString m_filename;
    QVector<Student> m_students;
};

