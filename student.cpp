#include "student.h"

Student::Student(int studentId, const QString &studentName, int studentAge, const QString &studentCourse)
    : id(studentId), name(studentName), age(studentAge), course(studentCourse)
{
}

QString Student::toLine() const
{
    return QString::number(id) + "|" + name + "|" + QString::number(age) + "|" + course;
}

std::optional<Student> Student::fromLine(const QString &line)
{
    const QStringList parts = line.split('|');
    if (parts.size() != 4)
    {
        return std::nullopt;
    }

    bool okId = false;
    bool okAge = false;
    const int parsedId = parts[0].toInt(&okId);
    const int parsedAge = parts[2].toInt(&okAge);

    if (!okId || !okAge)
    {
        return std::nullopt;
    }

    Student student(parsedId, parts[1], parsedAge, parts[3]);
    return student;
}
