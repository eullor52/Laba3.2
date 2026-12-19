#pragma once

#include <QBrush>
#include <QFont>
#include <QFontMetrics>
#include <QGraphicsScene>
#include <QPen>
#include <algorithm>
#include <vector>

#include "../include/BPlusTreeSnapshot.hpp"

QString SnapshotNodeLabel(const BPlusNodeSnapshot& node);
void DrawBPlusTreeSnapshot(QGraphicsScene* scene, const BPlusTreeSnapshot& shot);

#include "TreeDiagram.tpp"
