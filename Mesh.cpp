#include "Mesh.h"

Mesh::Mesh(const float* vertices, int vertexCount, const QString& texturePath, bool isPixelArt) : m_vertexCount(vertexCount) , is_pixel_art(isPixelArt) {
    initializeOpenGLFunctions();
    m_vertexCount = vertexCount;

    int size = vertexCount * 5 * sizeof(float);
    setupMesh(vertices, size);

    loadTexture(texturePath);
}

Mesh::~Mesh() {
    if (m_VAO != 0) {
        glDeleteVertexArrays(1, &m_VAO);
    }
    if (m_VBO != 0) {
        glDeleteBuffers(1, &m_VBO);
    }
    if (m_textureID != 0) {
        glDeleteTextures(1, &m_textureID);
    }
}

void Mesh::Draw(Shader* shader) {
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, m_textureID);
    shader->setInt("ourTexture", 0);

    glBindVertexArray(m_VAO);
    glDrawArrays(GL_TRIANGLES, 0, m_vertexCount);

    glBindVertexArray(0);
    glBindTexture(GL_TEXTURE_2D, 0);
}

void Mesh::setupMesh(const float* vertices, int size) {
    glGenVertexArrays(1, &m_VAO);
    glGenBuffers(1, &m_VBO);

    glBindVertexArray(m_VAO);

    glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
    glBufferData(GL_ARRAY_BUFFER, size, vertices, GL_STATIC_DRAW);

    int stride = 5 * sizeof(float);

    // 0-й атрибут: Позиция (X, Y, Z)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void*)0);
    glEnableVertexAttribArray(0);

    // 1-й атрибут: Текстурные координаты (U, V)
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, stride, (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // Отвязываем VAO и VBO, чтобы случайно не перезаписать настройки
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void Mesh::loadTexture(const QString& path) {
    glGenTextures(1, &m_textureID);
    glBindTexture(GL_TEXTURE_2D, m_textureID);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, is_pixel_art ? GL_NEAREST_MIPMAP_NEAREST : GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, is_pixel_art ? GL_NEAREST : GL_LINEAR);

    QImage img;
    if (!img.load(path)) {
        qDebug() << "Ошибка: Не удалось загрузить текстуру по пути:" << path;
        img = QImage(1, 1, QImage::Format_RGB32);
        img.fill(Qt::white);
    }

    QImage convertedImg = img.convertToFormat(QImage::Format_RGBA8888).mirrored(false, true);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, convertedImg.width(), convertedImg.height(),
                 0, GL_RGBA, GL_UNSIGNED_BYTE, convertedImg.bits());
    glGenerateMipmap(GL_TEXTURE_2D);

    glBindTexture(GL_TEXTURE_2D, 0);
}