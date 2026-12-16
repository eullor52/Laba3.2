#include "MainWindow.h"

#include <QFrame>
#include <QGraphicsTextItem>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QPainter>
#include <QScrollArea>
#include <QSizePolicy>
#include <QSplitter>
#include <QVBoxLayout>
#include <algorithm>
#include <chrono>
#include <numeric>
#include <random>
#include <vector>

#include "../include/BPlusTree.hpp"
#include "../include/exceptions.h"
#include "PersonModul.h"
#include "TreeDiagram.h"

namespace {
QString elapsedText(std::chrono::steady_clock::time_point start) {
    const double ms = std::chrono::duration<double, std::milli>(
        std::chrono::steady_clock::now() - start).count();
    if (ms < 1.0) {
        return QString("%1 мкс").arg(ms * 1000.0, 0, 'f', 2);
    }
    return QString("%1 мс").arg(ms, 0, 'f', 3);
}
}

MainWindow::MainWindow() {
    auto *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    setWindowTitle("Индексирование массива");
    resize(1280, 820);

    mainLayout = new QGridLayout(centralWidget);

    addButton = new QPushButton("Добавить");
    removeButton = new QPushButton("Удалить");
    getButton = new QPushButton("Получить");
    getRangeButton = new QPushButton("Получить диапазон");
    cleanButton  = new QPushButton("Очистить");
    generateButton = new QPushButton("Сгенерировать");

    typeBox = new QComboBox();
    keyBox = new QComboBox();
    tBox = new QComboBox();
    generateCountBox = new QComboBox();
    buildIndexButton = new QPushButton("Построить индекс");

    sourceData = new QTextEdit();
    resultText = new QTextEdit();
    sourceData->setReadOnly(true);
    resultText->setReadOnly(true);
    sourceData->setPlaceholderText("Исходный массив");
    resultText->setPlaceholderText("Результат поиска");

    proccesInfo = new QTabWidget();

    auto *logPage = new QWidget();
    auto *logLayout = new QVBoxLayout(logPage);
    logsEdit = new QPlainTextEdit();
    logsEdit->setReadOnly(true);
    cleanLogsButton = new QPushButton("Очистить логи");
    logLayout->addWidget(cleanLogsButton, 1);
    logLayout->addWidget(logsEdit, 3);
    proccesInfo->addTab(logPage, "Логи");

    auto *treePage = new QWidget();
    auto *treeLayout = new QGridLayout(treePage);
    treeScene = new QGraphicsScene(this);
    treeView = new QGraphicsView();
    treeView->setScene(treeScene);
    treeView->setRenderHint(QPainter::Antialiasing);
    treeView->setDragMode(QGraphicsView::ScrollHandDrag);
    zoomInButton = new QPushButton("+");
    zoomOutButton = new QPushButton("-");
    fitTreeButton = new QPushButton("сбросить");
    treeLayout->addWidget(zoomInButton, 0, 0, 1, 1);
    treeLayout->addWidget(zoomOutButton, 0, 1, 1, 1);
    treeLayout->addWidget(fitTreeButton, 0, 2, 1, 2);
    treeLayout->addWidget(treeView, 1, 0, 3, 4);
    proccesInfo->addTab(treePage, "дерево");

    auto *benchPage = new QWidget();
    auto *benchLayout = new QGridLayout(benchPage);
    numberBox = new QComboBox();
    benchTBox = new QComboBox();
    runButton = new QPushButton("Запустить");
    benchChart = new QChart();
    benchView = new QChartView();
    benchView->setChart(benchChart);
    benchChart->setTitle("Время построения B+ дерева");

    axisX = new QValueAxis(benchChart);
    axisX->setTitleText("Количество элементов (N)");
    axisX->setLabelFormat("%d");
    axisY = new QValueAxis(benchChart);
    axisY->setTitleText("Время (мс)");
    axisY->setLabelFormat("%.2f");

    seriesRandom  = new QLineSeries(benchChart);
    seriesSorted  = new QLineSeries(benchChart);
    seriesReverse = new QLineSeries(benchChart);
    seriesRandom->setName("Случайная");
    seriesSorted->setName("По возрастанию");
    seriesReverse->setName("По убыванию");

    benchChart->addSeries(seriesRandom);
    benchChart->addSeries(seriesSorted);
    benchChart->addSeries(seriesReverse);
    benchChart->addAxis(axisX, Qt::AlignBottom);
    benchChart->addAxis(axisY, Qt::AlignLeft);
    seriesRandom->attachAxis(axisX);
    seriesRandom->attachAxis(axisY);
    seriesReverse->attachAxis(axisX);
    seriesReverse->attachAxis(axisY);
    seriesSorted->attachAxis(axisX);
    seriesSorted->attachAxis(axisY);

    benchLayout->addWidget(numberBox, 0, 0, 1, 1);
    benchLayout->addWidget(benchTBox, 0, 1, 1, 1);
    benchLayout->addWidget(runButton, 0, 2 , 1, 2);
    benchLayout->addWidget(benchView, 1, 0, 3, 4);
    proccesInfo->addTab(benchPage, "benchmarks");

    leftPanel = new QWidget();
    leftPanel->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Minimum);
    leftLayout = new QGridLayout(leftPanel);
    leftLayout->setContentsMargins(8, 8, 8, 8);
    leftLayout->setHorizontalSpacing(8);
    leftLayout->setVerticalSpacing(8);
    leftLayout->setSizeConstraint(QLayout::SetMinimumSize);

    leftLayout->addWidget(typeBox, 0, 0, 1, 1);
    leftLayout->addWidget(keyBox, 0, 1, 1, 1);
    leftLayout->addWidget(getButton, 2, 0, 1, 2);
    leftLayout->addWidget(removeButton, 4, 0, 1, 2);
    leftLayout->addWidget(getRangeButton, 6, 0, 1, 2);
    leftLayout->addWidget(addButton, 8, 0, 1, 2);
    leftLayout->addWidget(tBox, 9, 0, 1, 1);
    leftLayout->addWidget(buildIndexButton, 9, 1, 1, 1);
    leftLayout->addWidget(generateCountBox, 10, 0, 1, 1);
    leftLayout->addWidget(generateButton, 10, 1, 1, 1);
    leftLayout->addWidget(cleanButton, 11, 0, 1, 2);

    auto *leftScroll = new QScrollArea();
    leftScroll->setWidget(leftPanel);
    leftScroll->setWidgetResizable(true);
    leftScroll->setFrameShape(QFrame::NoFrame);
    leftScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    leftScroll->setMinimumWidth(340);
    leftScroll->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Expanding);

    auto *topDataPanel = new QWidget();
    auto *topDataLayout = new QHBoxLayout(topDataPanel);
    topDataLayout->setContentsMargins(0, 0, 0, 0);
    topDataLayout->addWidget(sourceData);
    topDataLayout->addWidget(resultText);

    auto *rightSplitter = new QSplitter(Qt::Vertical);
    rightSplitter->addWidget(topDataPanel);
    rightSplitter->addWidget(proccesInfo);
    rightSplitter->setStretchFactor(0, 1);
    rightSplitter->setStretchFactor(1, 3);

    auto *mainSplitter = new QSplitter(Qt::Horizontal, centralWidget);
    mainSplitter->addWidget(leftScroll);
    mainSplitter->addWidget(rightSplitter);
    mainSplitter->setChildrenCollapsible(false);
    mainSplitter->setStretchFactor(0, 0);
    mainSplitter->setStretchFactor(1, 1);
    mainSplitter->setSizes({380, 900});

    mainLayout->addWidget(mainSplitter, 0, 0);

    for (int t = 2; t <= 8; ++t) {
        tBox->addItem(QString("t = %1").arg(t), t);
        benchTBox->addItem(QString("t = %1").arg(t), t);
    }
    for (int n : {10, 25, 50, 100}) {
        generateCountBox->addItem(QString("N = %1").arg(n), n);
    }
    for (int n : {100, 500, 1000, 2000, 5000}) {
        numberBox->addItem(QString::number(n), n);
    }

    typeBox->addItem("Персона");

    connect(addButton, &QPushButton::clicked, this, &MainWindow::onAddButtonClicked);
    connect(removeButton, &QPushButton::clicked, this, &MainWindow::onRemoveButtonClicked);
    connect(getButton, &QPushButton::clicked, this, &MainWindow::onGetButtonClicked);
    connect(getRangeButton, &QPushButton::clicked, this, &MainWindow::onGetRangeButtonClicked);
    connect(cleanButton, &QPushButton::clicked, this, &MainWindow::onCleanButtonClicked);
    connect(generateButton, &QPushButton::clicked, this, &MainWindow::onGenerateButtonClicked);
    connect(buildIndexButton, &QPushButton::clicked, this, &MainWindow::onBuildIndexButtonClicked);
    connect(cleanLogsButton, &QPushButton::clicked, this, &MainWindow::cleanLogsButtonClicked);
    connect(zoomInButton, &QPushButton::clicked, this, &MainWindow::onZoomInButtonClicked);
    connect(zoomOutButton, &QPushButton::clicked, this, &MainWindow::onZoomOutButtonClicked);
    connect(fitTreeButton, &QPushButton::clicked, this, &MainWindow::onFitTreeButtonClicked);
    connect(runButton, &QPushButton::clicked, this, &MainWindow::onRunBenchButtonClicked);
    connect(typeBox, &QComboBox::currentIndexChanged, this, &MainWindow::onTypeChanged);
    connect(keyBox, &QComboBox::currentIndexChanged, this, &MainWindow::onKeyChanged);

    applyType();
}

void MainWindow::logMessage(const QString &text) {
    logsEdit->appendPlainText(text);
}

void MainWindow::refreshSource() {
    if (!dataManager) {
        sourceData->clear();
        return;
    }
    sourceData->setPlainText(QString::fromStdString(dataManager->FormatArray()));
}

void MainWindow::refreshTreeView() {
    treeScene->clear();
    if (!dataManager || !dataManager->IsIndexBuilt()) {
        return;
    }

    const BPlusTreeSnapshot shot = dataManager->GetIndexSnapshot();
    if (shot.nodes.GetLength() == 0) {
        auto *item = treeScene->addText("Дерево пусто");
        item->setDefaultTextColor(Qt::black);
        treeView->fitInView(treeScene->itemsBoundingRect(), Qt::KeepAspectRatio);
        return;
    }

    DrawBPlusTreeSnapshot(treeScene, shot);
    treeView->setSceneRect(treeScene->itemsBoundingRect().adjusted(-20, -20, 20, 20));
    treeView->fitInView(treeScene->sceneRect(), Qt::KeepAspectRatio);
}

std::size_t MainWindow::currentT() const {
    return static_cast<std::size_t>(tBox->currentData().toInt());
}

std::size_t MainWindow::currentKeyIndex() const {
    const int index = keyBox->currentIndex();
    return index < 0 ? 0 : static_cast<std::size_t>(index);
}

bool MainWindow::runAction(const std::function<void()> &action) {
    try {
        action();
        return true;
    } catch (const Exception &error) {
        logMessage(QString("Ошибка: %1").arg(error.what()));
        QMessageBox::warning(this, "Ошибка", error.what());
        return false;
    } catch (const std::exception &error) {
        logMessage(QString("Ошибка: %1").arg(error.what()));
        QMessageBox::warning(this, "Ошибка", error.what());
        return false;
    }
}

void MainWindow::rebuildKeyPanels() {
    if (!typedModul) {
        return;
    }
    const std::size_t keyIndex = currentKeyIndex();
    if (dataManager) {
        dataManager->SetActiveKey(keyIndex);
    }

    replaceRowWidget(1, getKeyPanel, typedModul->CreateKeyPanel(keyIndex, leftPanel));
    replaceRowWidget(3, removeKeyPanel, typedModul->CreateKeyPanel(keyIndex, leftPanel));

    if (rangeHost) {
        leftLayout->removeWidget(rangeHost);
        rangeHost->deleteLater();
        rangeHost = nullptr;
        rangeFromPanel = nullptr;
        rangeToPanel = nullptr;
    }
    rangeHost = new QWidget(leftPanel);
    rangeHost->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Minimum);
    auto *rangeLayout = new QHBoxLayout(rangeHost);
    rangeLayout->setContentsMargins(0, 0, 0, 0);
    rangeLayout->setSpacing(8);
    rangeFromPanel = typedModul->CreateKeyPanel(keyIndex, rangeHost);
    rangeToPanel = typedModul->CreateKeyPanel(keyIndex, rangeHost);
    rangeFromPanel->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Minimum);
    rangeToPanel->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Minimum);
    rangeLayout->addWidget(rangeFromPanel);
    rangeLayout->addWidget(rangeToPanel);
    leftLayout->addWidget(rangeHost, 5, 0, 1, 2);

    refreshTreeView();
}

void MainWindow::applyType() {
    typedModul = std::make_unique<PersonModul>();
    dataManager = typedModul->CreateDataManager();

    keyBox->blockSignals(true);
    keyBox->clear();
    const auto names = typedModul->GetKeyNames();
    for (std::size_t i = 0; i < names.GetLength(); ++i) {
        keyBox->addItem(QString::fromStdString(names.Get(i)));
    }
    if (keyBox->count() > 0) {
        keyBox->setCurrentIndex(0);
    }
    keyBox->blockSignals(false);

    replaceRowWidget(7, valuePanel, typedModul->CreateValuePanel(leftPanel));
    rebuildKeyPanels();
    resultText->clear();
    refreshSource();
    logMessage(QString("Выбран тип: %1").arg(QString::fromStdString(typedModul->GetTypeName())));
}

void MainWindow::onGenerateButtonClicked() {
    runAction([this]() {
        const int count = generateCountBox->currentData().toInt();
        dataManager->Generate(static_cast<std::size_t>(count));
        refreshSource();
        refreshTreeView();
        resultText->clear();
        logMessage(QString("Сгенерировано записей: %1").arg(count));
    });
}

void MainWindow::onAddButtonClicked() {
    runAction([this]() {
        const auto value = valuePanel->ParseValue();
        const auto start = std::chrono::steady_clock::now();
        dataManager->Add(value);
        const QString elapsed = elapsedText(start);
        valuePanel->Clean();
        refreshSource();
        refreshTreeView();
        logMessage(QString("Элемент добавлен, время: %1").arg(elapsed));
    });
}

void MainWindow::onRemoveButtonClicked() {
    runAction([this]() {
        const auto key = removeKeyPanel->ParseKey();
        const auto start = std::chrono::steady_clock::now();
        dataManager->Remove(key);
        const QString elapsed = elapsedText(start);
        refreshSource();
        refreshTreeView();
        logMessage(QString("Элемент удалён, время: %1").arg(elapsed));
    });
}

void MainWindow::onGetButtonClicked() {
    runAction([this]() {
        const auto key = getKeyPanel->ParseKey();
        const auto start = std::chrono::steady_clock::now();
        const std::string text = dataManager->GetFormatted(key);
        const QString elapsed = elapsedText(start);
        resultText->setPlainText(QString::fromStdString(text));
        logMessage(QString("Выполнен поиск по ключу, время: %1").arg(elapsed));
    });
}

void MainWindow::onGetRangeButtonClicked() {
    runAction([this]() {
        const auto from = rangeFromPanel->ParseKey();
        const auto to = rangeToPanel->ParseKey();
        const auto start = std::chrono::steady_clock::now();
        const std::string text = dataManager->GetFormattedRange(from, to);
        const QString elapsed = elapsedText(start);
        resultText->setPlainText(QString::fromStdString(text));
        logMessage(QString("Выполнен поиск по диапазону, время: %1").arg(elapsed));
    });
}

void MainWindow::onCleanButtonClicked() {
    runAction([this]() {
        dataManager->Clean();
        if (getKeyPanel) getKeyPanel->Clean();
        if (removeKeyPanel) removeKeyPanel->Clean();
        if (rangeFromPanel) rangeFromPanel->Clean();
        if (rangeToPanel) rangeToPanel->Clean();
        if (valuePanel) valuePanel->Clean();
        resultText->clear();
        refreshSource();
        refreshTreeView();
        logMessage("Данные очищены");
    });
}

void MainWindow::onBuildIndexButtonClicked() {
    runAction([this]() {
        const std::size_t t = currentT();
        const auto start = std::chrono::steady_clock::now();
        dataManager->BuildIndex(t);
        const QString elapsed = elapsedText(start);
        refreshTreeView();
        logMessage(QString("Индекс построен, t = %1, время: %2").arg(t).arg(elapsed));
    });
}

void MainWindow::cleanLogsButtonClicked() {
    logsEdit->clear();
}

void MainWindow::onZoomInButtonClicked() {
    treeView->scale(1.2, 1.2);
}

void MainWindow::onZoomOutButtonClicked() {
    treeView->scale(1.0 / 1.2, 1.0 / 1.2);
}

void MainWindow::onFitTreeButtonClicked() {
    treeView->resetTransform();
    treeView->fitInView(treeScene->itemsBoundingRect(), Qt::KeepAspectRatio);
}

void MainWindow::onRunBenchButtonClicked() {
    runAction([this]() {
        seriesRandom->clear();
        seriesSorted->clear();
        seriesReverse->clear();

        const int t = benchTBox->currentData().toInt();
        double maxY = 1.0;
        int maxN = 1;

        auto measure = [t](const std::vector<int> &keys) {
            BPlusTree<int, int> tree(static_cast<std::size_t>(t));
            const auto start = std::chrono::high_resolution_clock::now();
            for (int key : keys) {
                tree.Add(key, key);
            }
            const auto end = std::chrono::high_resolution_clock::now();
            return std::chrono::duration<double, std::milli>(end - start).count();
        };

        for (int i = 0; i < numberBox->count(); ++i) {
            const int n = numberBox->itemData(i).toInt();
            std::vector<int> keys(static_cast<std::size_t>(n));
            std::iota(keys.begin(), keys.end(), 0);

            const double sortedMs = measure(keys);
            std::vector<int> reversed = keys;
            std::reverse(reversed.begin(), reversed.end());
            const double reverseMs = measure(reversed);
            std::vector<int> shuffled = keys;
            std::mt19937 rng{std::random_device{}()};
            std::shuffle(shuffled.begin(), shuffled.end(), rng);
            const double randomMs = measure(shuffled);

            seriesSorted->append(n, sortedMs);
            seriesReverse->append(n, reverseMs);
            seriesRandom->append(n, randomMs);
            maxY = std::max({maxY, sortedMs, reverseMs, randomMs});
            maxN = n;
        }

        axisX->setRange(0, maxN);
        axisY->setRange(0, maxY * 1.2);
        logMessage(QString("Benchmark завершён, t = %1").arg(t));
    });
}

void MainWindow::onKeyChanged() {
    runAction([this]() {
        rebuildKeyPanels();
        resultText->clear();
        logMessage(QString("Выбран ключ: %1").arg(keyBox->currentText()));
    });
}

void MainWindow::onTypeChanged() {
    runAction([this]() {
        applyType();
    });
}
