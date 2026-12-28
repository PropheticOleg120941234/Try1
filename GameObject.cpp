#include "GameObject.h"

GameObject::GameObject(const QString& name, Mesh* mesh)
    : m_name(name), m_mesh(mesh)
{
}

void GameObject::update(float dt) {
    prevRotation = transform.rotation;
    transform.rotation += rotationSpeed * dt;
}

void GameObject::draw(Shader* shader, const QMatrix4x4& viewProjection, float alpha) {
    if (!m_mesh) return;

    // Считаем интерполированный поворот для плавности между физическими тиками
    Transform renderTransform = transform;
    renderTransform.rotation = prevRotation * (1.0f - alpha) + transform.rotation * alpha;

    QMatrix4x4 model = renderTransform.getModelMatrix();
    QMatrix4x4 transformMatrix = viewProjection * model;

    shader->setMat4("transform", transformMatrix);
    m_mesh->Draw(shader);
}