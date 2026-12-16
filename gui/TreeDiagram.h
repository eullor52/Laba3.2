#pragma once

#include <QBrush>
#include <QFont>
#include <QFontMetrics>
#include <QGraphicsScene>
#include <QPen>
#include <algorithm>
#include <vector>

#include "../include/BPlusTreeSnapshot.hpp"

inline QString SnapshotNodeLabel(const BPlusNodeSnapshot& node) {
    QString text;
    const std::size_t keyCount = node.keys.GetLength();
    for (std::size_t i = 0; i < keyCount; ++i) {
        if (i != 0) {
            text += " | ";
        }
        text += QString::fromStdString(node.keys.Get(i));
        if (node.leaf && i < node.values.GetLength()) {
            text += ":" + QString::fromStdString(node.values.Get(i));
        }
    }
    if (text.isEmpty()) {
        text = "∅";
    }
    return text;
}

inline void DrawBPlusTreeSnapshot(QGraphicsScene* scene, const BPlusTreeSnapshot& shot) {
    const int count = static_cast<int>(shot.nodes.GetLength());
    if (!scene || count == 0) {
        return;
    }

    const qreal levelGap = 110.0;
    const qreal nodeHeight = 46.0;
    const qreal hGap = 24.0;
    const qreal margin = 30.0;
    const QFont font("Consolas", 9);
    const QFontMetrics metrics(font);

    std::vector<qreal> xs(count, 0.0);
    std::vector<qreal> ys(count, 0.0);
    std::vector<qreal> ws(count, 90.0);
    int maxLevel = 0;

    for (int i = 0; i < count; ++i) {
        const auto& node = shot.nodes.Get(static_cast<std::size_t>(i));
        maxLevel = std::max(maxLevel, node.level);
        const QString label = SnapshotNodeLabel(node);
        ws[static_cast<std::size_t>(i)] = std::max(90.0, metrics.horizontalAdvance(label) + 24.0);
        ys[static_cast<std::size_t>(i)] = node.level * levelGap;
    }

    int leaf = -1;
    for (int i = 0; i < count; ++i) {
        const auto& node = shot.nodes.Get(static_cast<std::size_t>(i));
        if (node.leaf && node.left < 0) {
            leaf = i;
            break;
        }
    }

    qreal cursor = 0.0;
    if (leaf >= 0) {
        int current = leaf;
        while (current >= 0) {
            xs[static_cast<std::size_t>(current)] = cursor;
            cursor += ws[static_cast<std::size_t>(current)] + hGap;
            current = shot.nodes.Get(static_cast<std::size_t>(current)).right;
        }
    } else {
        for (int i = 0; i < count; ++i) {
            if (!shot.nodes.Get(static_cast<std::size_t>(i)).leaf) {
                continue;
            }
            xs[static_cast<std::size_t>(i)] = cursor;
            cursor += ws[static_cast<std::size_t>(i)] + hGap;
        }
    }

    for (int level = maxLevel - 1; level >= 0; --level) {
        std::vector<int> atLevel;
        for (int i = 0; i < count; ++i) {
            if (shot.nodes.Get(static_cast<std::size_t>(i)).level == level) {
                atLevel.push_back(i);
            }
        }
        for (int id : atLevel) {
            const auto& node = shot.nodes.Get(static_cast<std::size_t>(id));
            if (node.children.GetLength() == 0) {
                continue;
            }
            const int first = node.children.Get(0);
            const int last = node.children.Get(node.children.GetLength() - 1);
            if (first < 0 || last < 0) {
                continue;
            }
            const qreal left = xs[static_cast<std::size_t>(first)];
            const qreal right = xs[static_cast<std::size_t>(last)] + ws[static_cast<std::size_t>(last)];
            xs[static_cast<std::size_t>(id)] = (left + right) / 2.0 - ws[static_cast<std::size_t>(id)] / 2.0;
        }
        std::sort(atLevel.begin(), atLevel.end(), [&](int a, int b) {
            return xs[static_cast<std::size_t>(a)] < xs[static_cast<std::size_t>(b)];
        });
        for (std::size_t i = 1; i < atLevel.size(); ++i) {
            const int prev = atLevel[i - 1];
            const int id = atLevel[i];
            const qreal minX = xs[static_cast<std::size_t>(prev)] + ws[static_cast<std::size_t>(prev)] + hGap;
            if (xs[static_cast<std::size_t>(id)] < minX) {
                xs[static_cast<std::size_t>(id)] = minX;
            }
        }
    }

    qreal minX = xs[0];
    for (int i = 1; i < count; ++i) {
        minX = std::min(minX, xs[static_cast<std::size_t>(i)]);
    }
    for (int i = 0; i < count; ++i) {
        xs[static_cast<std::size_t>(i)] += margin - minX;
        ys[static_cast<std::size_t>(i)] += margin;
    }

    const QPen edgePen(QColor(90, 90, 90), 1.4);
    const QPen linkPen(QColor(46, 125, 50), 1.2, Qt::DashLine);
    const QPen nodePen(QColor(33, 33, 33), 1.4);

    for (int i = 0; i < count; ++i) {
        const auto& node = shot.nodes.Get(static_cast<std::size_t>(i));
        const qreal x = xs[static_cast<std::size_t>(i)];
        const qreal y = ys[static_cast<std::size_t>(i)];
        const qreal w = ws[static_cast<std::size_t>(i)];
        for (std::size_t c = 0; c < node.children.GetLength(); ++c) {
            const int child = node.children.Get(c);
            if (child < 0) {
                continue;
            }
            scene->addLine(
                x + w / 2.0,
                y + nodeHeight,
                xs[static_cast<std::size_t>(child)] + ws[static_cast<std::size_t>(child)] / 2.0,
                ys[static_cast<std::size_t>(child)],
                edgePen
            );
        }
        if (node.leaf && node.right >= 0) {
            scene->addLine(
                x + w,
                y + nodeHeight / 2.0,
                xs[static_cast<std::size_t>(node.right)],
                ys[static_cast<std::size_t>(node.right)] + nodeHeight / 2.0,
                linkPen
            );
        }
    }

    for (int i = 0; i < count; ++i) {
        const auto& node = shot.nodes.Get(static_cast<std::size_t>(i));
        const qreal x = xs[static_cast<std::size_t>(i)];
        const qreal y = ys[static_cast<std::size_t>(i)];
        const qreal w = ws[static_cast<std::size_t>(i)];
        QColor fill(227, 242, 253);
        if (node.leaf) {
            fill = QColor(232, 245, 233);
        }
        if (i == shot.root) {
            fill = node.leaf ? QColor(255, 249, 196) : QColor(255, 236, 179);
        }
        auto *rect = scene->addRect(x, y, w, nodeHeight, nodePen, QBrush(fill));
        rect->setZValue(1);
        auto *label = scene->addText(SnapshotNodeLabel(node), font);
        label->setDefaultTextColor(Qt::black);
        label->setZValue(2);
        const QRectF box = label->boundingRect();
        label->setPos(x + (w - box.width()) / 2.0, y + (nodeHeight - box.height()) / 2.0);
    }
}
