#pragma once

#include "CIRCUIT/Circuit.h"

#include <QGraphicsView>

class QGraphicsScene;

void populateScene(const Circuit& circuit, QGraphicsScene& scene);

class CircuitView final : public QGraphicsView {
public:
    explicit CircuitView(const Circuit& circuit);
};

