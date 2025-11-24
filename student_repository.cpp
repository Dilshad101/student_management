#include "student_repository.h"

#include <QFile>
#include <QTextStream>

StudentRepository::StudentRepository(QString filename)
    : m_filename(std::move(filename))
{
}

const QVector<Student> &StudentRepository::all() const
{
    return m_students;
}

void StudentRepository::addOrUpdate(const Student &student)
{
    for (Student &existing : m_students)
    {
        if (existing.id == student.id)
        {
            existing = student;
            return;
        }
    }
    m_students.push_back(student);
}

bool StudentRepository::removeById(int id)
{
    for (auto it = m_students.begin(); it != m_students.end(); ++it)
    {
        if (it->id == id)
        {
            m_students.erase(it);
            return true;
        }
    }
    return false;
}

std::optional<Student> StudentRepository::findById(int id) const
{
    for (const Student &student : m_students)
    {
        if (student.id == id)
        {
            return student;
        }
    }
    return std::nullopt;
}

void StudentRepository::clear()
{
    m_students.clear();
}

bool StudentRepository::load()
{
    QFile file(m_filename);
    if (!file.exists())
    {
        // Not an error; treat as empty list
        m_students.clear();
        return true;
    }

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        return false;
    }

    QTextStream in(&file);
    m_students.clear();

    while (!in.atEnd())
    {
        const QString line = in.readLine().trimmed();
        if (line.isEmpty())
        {
            continue;
        }

        const std::optional<Student> student = Student::fromLine(line);
        if (student.has_value())
        {
            addOrUpdate(student.value());
        }
    }

    return true;
}

bool StudentRepository::save() const
{
    QFile file(m_filename);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        return false;
    }

    QTextStream out(&file);
    for (const Student &student : m_students)
    {
        out << student.toLine() << '\n';
    }
    return true;
}
