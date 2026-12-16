#pragma once

#include <QChart>
#include <QChartView>
#include <QComboBox>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QGridLayout>
#include <QLineSeries>
#include <QMainWindow>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QSizePolicy>
#include <QTabWidget>
#include <QTextEdit>
#include <QValueAxis>
#include <functional>
#include <memory>

#include "DataManager.h"
#include "KeyPanel.h"
#include "TypedModul.h"
#include "ValuePanel.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow();
    ~MainWindow() override = default;

private:
    std::unique_ptr<TypedModul> typedModul;
    std::unique_ptr<DataManager> dataManager;

    QGridLayout* mainLayout = nullptr;
    QWidget* leftPanel = nullptr;
    QGridLayout* leftLayout = nullptr;

    QComboBox* typeBox = nullptr;
    QComboBox* keyBox = nullptr;
    QComboBox* tBox = nullptr;
    QComboBox* generateCountBox = nullptr;

    QTextEdit* sourceData = nullptr;
    QTextEdit* resultText = nullptr;

    QPushButton* generateButton = nullptr;
    QPushButton* addButton = nullptr;
    QPushButton* removeButton = nullptr;
    QPushButton* getButton = nullptr;
    QPushButton* getRangeButton = nullptr;
    QPushButton* cleanButton = nullptr;
    QPushButton* buildIndexButton = nullptr;

    KeyPanel* getKeyPanel = nullptr;
    KeyPanel* removeKeyPanel = nullptr;
    KeyPanel* rangeFromPanel = nullptr;
    KeyPanel* rangeToPanel = nullptr;
    QWidget* rangeHost = nullptr;
    ValuePanel* valuePanel = nullptr;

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

    void logMessage(const QString& text);
    void refreshSource();
    void refreshTreeView();
    void applyType();
    void rebuildKeyPanels();
    template <typename Panel>
    void replaceRowWidget(int row, Panel*& slot, Panel* widget) {
        if (slot) {
            leftLayout->removeWidget(slot);
            slot->deleteLater();
            slot = nullptr;
        }
        slot = widget;
        slot->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Minimum);
        leftLayout->addWidget(slot, row, 0, 1, 2);
    }
    [[nodiscard]] std::size_t currentT() const;
    [[nodiscard]] std::size_t currentKeyIndex() const;
    bool runAction(const std::function<void()>& action);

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
