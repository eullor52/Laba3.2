#pragma once

#include <QMainWindow>
#include <QLayout>
#include <QComboBox>
#include <QPushButton>
#include <QPlainTextEdit>
#include <QChartView>
#include <QLineSeries>
#include <QValueAxis>

#include "TypedModul.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow();
    ~MainWindow() override = default;

private:

    std::unique_ptr<TypedModul> typedModul = nullptr;

    QGridLayout* mainLayout = nullptr;

    QComboBox* typeBox = nullptr;
    QComboBox* keyBox = nullptr;
    QComboBox* tBox = nullptr;

    QTextEdit* sourceData = nullptr;
    QTextEdit* resultText = nullptr;

    QPushButton* generateButton = nullptr;
    QPushButton* addButton = nullptr;
    QPushButton* removeButton = nullptr;
    QPushButton* getButton = nullptr;
    QPushButton* getRangeButton = nullptr;
    QPushButton* cleanButton = nullptr;
    QPushButton* buildIndexButton = nullptr;

    QTabWidget* proccesInfo = nullptr;

    QGraphicsScene* treeScene = nullptr;
    QGraphicsView* treeView = nullptr;
    QPushButton* zoomInButton = nullptr;
    QPushButton* zoomOutButton = nullptr;
    QPushButton* fitTreeButton = nullptr;

    QPlainTextEdit* logsEdit = nullptr;
    QPushButton* cleanLogsButton = nullptr;

    QChart* benchChart = nullptr;
    QChartView* benchView  = nullptr;
    QPushButton* runButton = nullptr;
    QComboBox* numberBox = nullptr;
    QComboBox* benchTBox = nullptr;
    QLineSeries* seriesRandom = nullptr;
    QLineSeries* seriesReverse = nullptr;
    QLineSeries* seriesSorted = nullptr;
    QValueAxis* axisY = nullptr;
    QValueAxis* axisX = nullptr;

private slots:
    void onGenerateButtonClicked();
    void onAddButtonClicked();
    void onRemoveButtonClicked();
    void onGetButtonClicked();
    void onGetRangeButtonClicked();
    void onCleanButtonClicked();
    void onBuildIndexButtonClicked();
    void cleanLogsButtonClicked();
    void onZoomInButtonClicked();
    void onZoomOutButtonClicked();
    void onFitTreeButtonClicked();
    void onRunBenchButtonClicked();
    void onKeyChanged();
    void onTypeChanged();
};
