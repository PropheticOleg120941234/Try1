#ifndef TRANSFORM_H
#define TRANSFORM_H

#include <QVector3D>
#include <QMatrix4x4>

struct Transform {
    QVector3D position = QVector3D(0.0f, 0.0f, 0.0f);
    QVector3D rotation = QVector3D(0.0f, 0.0f, 0.0f); // Углы Эйлера (Pitch, Yaw, Roll) в градусах
    QVector3D scale    = QVector3D(1.0f, 1.0f, 1.0f);

    // Собирает итоговую матрицу модели (Model Matrix)
    QMatrix4x4 getModelMatrix() const {
        QMatrix4x4 model;
        model.setToIdentity();

        // Порядок в OpenGL строгий: Сначала перенос -> Поворот -> Масштаб
        model.translate(position);

        model.rotate(rotation.x(), 1.0f, 0.0f, 0.0f);
        model.rotate(rotation.y(), 0.0f, 1.0f, 0.0f);
        model.rotate(rotation.z(), 0.0f, 0.0f, 1.0f);

        model.scale(scale);
        return model;
    }
};

#endif // TRANSFORM_H
