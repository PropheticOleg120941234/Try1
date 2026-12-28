#ifndef MESH_H
#define MESH_H

#include <QOpenGLFunctions_4_1_Core>
#include <QOpenGLShaderProgram>
#include <QString>
#include <QVector>
#include <QImage>

#include "Shader.h"

// Наследуемся от функций OpenGL, чтобы внутри класса были доступны команды glGen... и glBind...
class Mesh : protected QOpenGLFunctions_4_1_Core {
public:
    // Конструктор принимает массив вершин и путь к текстуре
    Mesh(const float* vertices, int vertexCount, const QString& texturePath, bool isPixelArt = false);
    ~Mesh();

    // Главный метод: рисует объект с помощью переданного шейдера
    void Draw(Shader* shader);

private:
    void setupMesh(const float* vertices, int size);
    void loadTexture(const QString& path);

    unsigned int m_VAO = 0;
    unsigned int m_VBO = 0;
    unsigned int m_textureID = 0;
    int m_vertexCount = 0; // Сколько вершин рисовать (для куба это 36)
    bool is_pixel_art;
};

#endif // MESH_H
