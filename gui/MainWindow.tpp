#pragma once

template <typename Panel>
void MainWindow::replaceRowWidget(int row, Panel*& slot, Panel* widget) {
    if (slot) {
        leftLayout->removeWidget(slot);
        slot->deleteLater();
        slot = nullptr;
    }
    slot = widget;
    slot->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Minimum);
    leftLayout->addWidget(slot, row, 0, 1, 2);
}
