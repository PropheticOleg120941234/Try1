#ifndef MATERIAL_H
#define MATERIAL_H

#include "Texture.h"
#include "Shader.h"
#include <QVector3D>
#include <QVector2D>

class Material {
public:
    explicit Material(Texture* texture = nullptr,
                      QVector3D color = QVector3D(1.0f, 1.0f, 1.0f),
                      QVector2D uvScale = QVector2D(1.0f, 1.0f));

    void apply(Shader* shader);

    Texture* texture = nullptr;
    QVector3D color;
    QVector2D uvScale;
};

#endif // MATERIAL_H
