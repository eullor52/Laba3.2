#include "MainWindow.h"

#include <QSplitter>

MainWindow::MainWindow() {
    auto *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    mainLayout = new QGridLayout(centralWidget);

    // add
    addButton = new QPushButton("Добавить");

    // remove
    removeButton = new QPushButton("Удалить");

    // get
    getButton = new QPushButton("Получить");

    // get range
    getRangeButton = new QPushButton("Получить диапазон");

    // other buttons
    cleanButton  = new QPushButton("Очистить");
    generateButton = new QPushButton("Сгенерировать");

    // types
    typeBox = new QComboBox();
    keyBox = new QComboBox();

    // tree
    tBox = new QComboBox();
    buildIndexButton = new QPushButton("Построить индекс");

    // text edits
    sourceData = new QTextEdit();
    resultText = new QTextEdit();

    proccesInfo = new QTabWidget();

    // logs
    auto *logPage = new QWidget();
    auto *logLayout = new QVBoxLayout(logPage);

    logsEdit = new QPlainTextEdit();

    cleanLogsButton = new QPushButton("Очистить логи");

    logLayout->addWidget(cleanLogsButton, 1);
    logLayout->addWidget(logsEdit, 3);

    proccesInfo->addTab(logPage, "Логи");



    // tree visual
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



    //benchmarks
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

    //  composition (left part)
    auto *leftPanel = new QWidget();
    auto *leftLayout = new QGridLayout(leftPanel);

    leftLayout->addWidget(typeBox, 0, 0, 1, 1);
    leftLayout->addWidget(keyBox, 0, 1, 1, 1);

    leftLayout->addWidget(getButton, 2, 0, 1, 2);

    leftLayout->addWidget(removeButton, 4, 0, 1, 2);

    leftLayout->addWidget(getRangeButton, 6, 0, 1, 2);

    leftLayout->addWidget(addButton, 8, 0, 1, 2);

    leftLayout->addWidget(tBox, 9, 0, 1, 1);
    leftLayout->addWidget(buildIndexButton, 9, 1, 1, 1);

    leftLayout->addWidget(generateButton, 10, 0, 1, 1);
    leftLayout->addWidget(cleanButton, 10, 1, 1, 1);
    leftLayout->setRowStretch(11, 1);

    //  composition (right top part)
    auto *topDataPanel = new QWidget();
    auto *topDataLayout = new QHBoxLayout(topDataPanel);
    topDataLayout->setContentsMargins(0, 0, 0, 0);
    topDataLayout->addWidget(sourceData);
    topDataLayout->addWidget(resultText);

    // composition (right down part)
    auto *rightSplitter = new QSplitter(Qt::Vertical);
    rightSplitter->addWidget(topDataPanel);
    rightSplitter->addWidget(proccesInfo);
    rightSplitter->setStretchFactor(0, 1);
    rightSplitter->setStretchFactor(1, 3);

    // main composition
    auto *mainSplitter = new QSplitter(Qt::Horizontal, centralWidget);
    mainSplitter->addWidget(leftPanel);
    mainSplitter->addWidget(rightSplitter);
    mainSplitter->setStretchFactor(0, 0);
    mainSplitter->setStretchFactor(1, 1);

    mainLayout->addWidget(mainSplitter, 0, 0);
}


