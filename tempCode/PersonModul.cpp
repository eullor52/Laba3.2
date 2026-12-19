#include "PersonModul.h"

#include <QFormLayout>
#include <QGroupBox>
#include <QLayout>
#include <QSizePolicy>
#include <QVBoxLayout>
#include <random>
#include <set>
#include <string>
#include <unordered_set>
#include <utility>

#include "../include/Person.hpp"
#include "../include/Tuple.hpp"
#include "../include/exceptions.h"
#include "TypedDataManager.h"
#include "TypedIndexController.h"

namespace {
template <typename TKey>
bool inClosedRange(const TKey &value, const std::any &start, const std::any &end) {
    const auto *from = std::any_cast<TKey>(&start);
    const auto *to = std::any_cast<TKey>(&end);
    if (!from || !to || *to < *from) {
        return false;
    }
    return !(value < *from) && !(*to < value);
}

void finishPanel(QWidget *panel, QGroupBox *groupBox) {
    auto *mainLayout = new QVBoxLayout(panel);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);
    mainLayout->addWidget(groupBox);
    mainLayout->setSizeConstraint(QLayout::SetMinimumSize);
    panel->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Minimum);
}

QFormLayout *makeForm(QGroupBox *groupBox) {
    auto *form = new QFormLayout(groupBox);
    form->setRowWrapPolicy(QFormLayout::DontWrapRows);
    form->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
    form->setFormAlignment(Qt::AlignLeft | Qt::AlignTop);
    form->setLabelAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    form->setHorizontalSpacing(12);
    form->setVerticalSpacing(6);
    form->setContentsMargins(8, 8, 8, 8);
    return form;
}
}

personIdKeyPanel::personIdKeyPanel(QWidget *parent) : KeyPanel(parent) {
    auto *groupBox = new QGroupBox("Ввод ключа (ID)");
    auto *form = makeForm(groupBox);

    idBox = new QSpinBox(groupBox);
    idBox->setMinimum(0);
    idBox->setMaximum(2000000000);
    idBox->setValue(0);

    form->addRow("ID", idBox);
    finishPanel(this, groupBox);
}

std::any personIdKeyPanel::ParseKey() const {
    return static_cast<unsigned>(idBox->value());
}

void personIdKeyPanel::Clean() {
    idBox->setValue(0);
}

personComplexKeyPanel::personComplexKeyPanel(QWidget *parent) : KeyPanel(parent) {
    auto *groupBox = new QGroupBox("Ввод ключа (имя + год рождения)");
    auto *form = makeForm(groupBox);

    nameEdit = new QLineEdit(groupBox);
    nameEdit->setPlaceholderText("Имя");

    birthYearBox = new QSpinBox(groupBox);
    birthYearBox->setMinimum(1949);
    birthYearBox->setMaximum(2026);
    birthYearBox->setValue(2000);

    form->addRow("Имя", nameEdit);
    form->addRow("Год рождения", birthYearBox);
    finishPanel(this, groupBox);
}

std::any personComplexKeyPanel::ParseKey() const {
    return Tuple<std::string, int>(nameEdit->text().toStdString(), birthYearBox->value());
}

void personComplexKeyPanel::Clean() {
    birthYearBox->setValue(2000);
    nameEdit->setText("");
}

personValuePanel::personValuePanel(QWidget *parent) : ValuePanel(parent) {
    auto *groupBox = new QGroupBox("Ввод персоны");
    auto *form = makeForm(groupBox);

    firstNameEdit = new QLineEdit(groupBox);
    firstNameEdit->setPlaceholderText("Имя");
    lastNameEdit = new QLineEdit(groupBox);
    lastNameEdit->setPlaceholderText("Фамилия");

    birthYearBox = new QSpinBox(groupBox);
    birthYearBox->setMinimum(1949);
    birthYearBox->setMaximum(2026);
    birthYearBox->setValue(2000);

    idBox = new QSpinBox(groupBox);
    idBox->setMinimum(0);
    idBox->setMaximum(2000000000);
    idBox->setValue(0);

    form->addRow("ID", idBox);
    form->addRow("Имя", firstNameEdit);
    form->addRow("Фамилия", lastNameEdit);
    form->addRow("Год рождения", birthYearBox);
    finishPanel(this, groupBox);
}

std::any personValuePanel::ParseValue() const {
    return Person(
        firstNameEdit->text().toStdString(),
        lastNameEdit->text().toStdString(),
        birthYearBox->value(),
        static_cast<unsigned>(idBox->value())
    );
}

void personValuePanel::Clean() {
    firstNameEdit->setText("");
    lastNameEdit->setText("");
    birthYearBox->setValue(2000);
    idBox->setValue(0);
}

std::string PersonModul::GetTypeName() const {
    return "Персона";
}

MutableArraySequence<std::string> PersonModul::GetKeyNames() const {
    MutableArraySequence<std::string> names;
    names.Append(std::string("ID"));
    names.Append(std::string("Имя и год"));
    return names;
}

std::unique_ptr<DataManager> PersonModul::CreateDataManager() {
    LinkedList<KeyBlock<Person>> keys;
    keys.Append(KeyBlock<Person>{
        "ID",
        [](QWidget *parent) { return new personIdKeyPanel(parent); },
        [](const Person &person) { return std::any(person.getId()); },
        [](std::size_t t) { return std::make_unique<TypedIndexController<unsigned>>(t); },
        [](const Person &person, const std::any &key) {
            const auto *id = std::any_cast<unsigned>(&key);
            return id && person.getId() == *id;
        },
        [](const Person &person, const std::any &start, const std::any &end) {
            return inClosedRange(person.getId(), start, end);
        }
    });
    keys.Append(KeyBlock<Person>{
        "Имя и год",
        [](QWidget *parent) { return new personComplexKeyPanel(parent); },
        [](const Person &person) {
            return std::any(Tuple<std::string, int>(person.getFirstName(), person.getBirthYear()));
        },
        [](std::size_t t) {
            return std::make_unique<TypedIndexController<Tuple<std::string, int>>>(t);
        },
        [](const Person &person, const std::any &key) {
            const auto *tuple = std::any_cast<Tuple<std::string, int>>(&key);
            return tuple && Tuple<std::string, int>(person.getFirstName(), person.getBirthYear()) == *tuple;
        },
        [](const Person &person, const std::any &start, const std::any &end) {
            return inClosedRange(
                Tuple<std::string, int>(person.getFirstName(), person.getBirthYear()),
                start,
                end
            );
        }
    });

    auto usedIds = std::make_shared<std::unordered_set<unsigned>>();
    auto usedNameYears = std::make_shared<std::set<std::pair<std::string, int>>>();
    auto formatter = [](Person person) {
        return std::to_string(person.getId()) + " | " + person.getFullName()
            + " | " + std::to_string(person.getBirthYear());
    };
    auto generator = [usedIds, usedNameYears]() {
        static constexpr const char *firstNames[] = {
            "Иван", "Анна", "Пётр", "Мария", "Олег", "Елена", "Алексей", "Ольга",
            "Дмитрий", "Наталья", "Сергей", "Екатерина", "Андрей", "Татьяна",
            "Николай", "Юлия", "Владимир", "Ирина", "Павел", "Светлана",
            "Михаил", "Анастасия", "Артём", "Дарья", "Роман", "Виктория",
            "Кирилл", "Полина", "Максим", "Алина", "Георгий", "София",
            "Никита", "Валерия", "Игорь", "Ксения", "Денис", "Людмила",
            "Станислав", "Вера", "Тимофей", "Александра", "Борис", "Галина",
            "Виктор", "Надежда", "Константин", "Любовь", "Юрий", "Тамара"
        };
        static constexpr const char *lastNames[] = {
            "Иванов", "Петров", "Сидоров", "Смирнова", "Кузнецов", "Попова",
            "Соколов", "Лебедева", "Новиков", "Морозова", "Волков", "Павлова",
            "Алексеев", "Васильева", "Фёдоров", "Михайлова", "Егоров", "Степанова",
            "Николаев", "Орлова", "Макаров", "Зайцева", "Захаров", "Козлова",
            "Григорьев", "Никитина", "Борисов", "Белова", "Киселёв", "Медведева",
            "Соловьёв", "Жукова", "Виноградов", "Крылова", "Беляев", "Комарова",
            "Тарасов", "Полякова", "Фролов", "Семенова", "Данилов", "Голубева",
            "Куликов", "Калинина", "Лазарев", "Громова", "Мельников", "Тихонова"
        };
        constexpr int firstCount = static_cast<int>(sizeof(firstNames) / sizeof(firstNames[0]));
        constexpr int lastCount = static_cast<int>(sizeof(lastNames) / sizeof(lastNames[0]));
        static thread_local std::mt19937 rng{std::random_device{}()};
        std::uniform_int_distribution<int> firstDist(0, firstCount - 1);
        std::uniform_int_distribution<int> lastDist(0, lastCount - 1);
        std::uniform_int_distribution<int> yearDist(1950, 2010);
        std::uniform_int_distribution<unsigned> idDist(1, 2000000000u);

        unsigned id = 0;
        for (int attempt = 0; attempt < 64; ++attempt) {
            const unsigned candidate = idDist(rng);
            if (usedIds->insert(candidate).second) {
                id = candidate;
                break;
            }
        }
        if (id == 0) {
            id = 2000000001u + static_cast<unsigned>(usedIds->size());
            usedIds->insert(id);
        }
        for (int attempt = 0; attempt < 16; ++attempt) {
            const char *first = firstNames[firstDist(rng)];
            const int year = yearDist(rng);
            if (usedNameYears->insert({first, year}).second) {
                return Person(first, lastNames[lastDist(rng)], year, id);
            }
        }

        const int year = 1950 + static_cast<int>(id % 61);
        std::string first = std::string(firstNames[static_cast<int>(id % static_cast<unsigned>(firstCount))])
            + std::to_string(id);
        usedNameYears->insert({first, year});
        return Person(
            first,
            lastNames[static_cast<int>(id % static_cast<unsigned>(lastCount))],
            year,
            id
        );
    };

    return std::make_unique<TypedDataManager<Person>>(
        keys,
        formatter,
        generator,
        [usedIds, usedNameYears]() {
            usedIds->clear();
            usedNameYears->clear();
        }
    );
}

ValuePanel *PersonModul::CreateValuePanel(QWidget *parent) {
    return new personValuePanel(parent);
}

KeyPanel *PersonModul::CreateKeyPanel(std::size_t keyIndex, QWidget *parent) {
    if (keyIndex == 0) {
        return new personIdKeyPanel(parent);
    }
    if (keyIndex == 1) {
        return new personComplexKeyPanel(parent);
    }
    throw LogicErrorException("Неверный индекс ключа");
}
