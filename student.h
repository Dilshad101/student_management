#pragma once

#include <optional>
#include <QString>

// Represents a simple student record
struct Student
{
    int id = 0;
    QString name;
    int age = 0;
    QString course;

    Student() = default;
    Student(int studentId, const QString &studentName, int studentAge, const QString &studentCourse);

    // Serialize the student to a single line string using '|' as delimiter
    [[nodiscard]] QString toLine() const;

    // Deserialize from a line; returns std::nullopt if parsing fails
    [[nodiscard]] static std::optional<Student> fromLine(const QString &line);
};

