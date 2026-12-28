#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H

#include "Transform.h"
#include "Mesh.h"
#include "Shader.h"
#include "Material.h"

#include <QOpenGLShaderProgram>
#include <QString>

class GameObject {
public:
    GameObject(const QString& name, Mesh* mesh);

    // Публичный Transform позволяет удобно менять координаты: obj->transform.position.setX(2.0f);
    Transform transform;

    // Для плавной интерполяции вращения (переносим логику из EngineViewport)
    QVector3D prevRotation = QVector3D(0.0f, 0.0f, 0.0f);
    QVector3D rotationSpeed = QVector3D(0.0f, 0.0f, 0.0f);

    void update(float dt);
    void draw(Shader* shader, const QMatrix4x4& viewProjection, float alpha);

    QString getName() const { return m_name; }

private:
    QString m_name;
    Mesh* m_mesh = nullptr;
    Material* m_material;
};

#endif // GAMEOBJECT_H
