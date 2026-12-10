#include "CubeMesh.h"

CubeMesh::CubeMesh()
{
    float vertices[] = {
        // back face
        -1,-1,-1,   1, 1,-1,   1,-1,-1,
         1, 1,-1,  -1,-1,-1,  -1, 1,-1,

        // front face
        -1,-1, 1,   1,-1, 1,   1, 1, 1,
         1, 1, 1,  -1, 1, 1,  -1,-1, 1,

        // left face
        -1, 1, 1,  -1, 1,-1,  -1,-1,-1,
        -1,-1,-1,  -1,-1, 1,  -1, 1, 1,

        // right face
         1, 1, 1,   1,-1,-1,   1, 1,-1,
         1,-1,-1,   1, 1, 1,   1,-1, 1,

        // bottom face
        -1,-1,-1,   1,-1,-1,   1,-1, 1,
         1,-1, 1,  -1,-1, 1,  -1,-1,-1,

        // top face
        -1, 1,-1,   1, 1, 1,   1, 1,-1,
         1, 1, 1,  -1, 1,-1,  -1, 1, 1
    };

    m_VertexBuffer = std::make_unique<VertexBuffer>(
        vertices,
        sizeof(vertices)
    );

    VertexBufferLayout layout;
    layout.PushFloat(3);

    m_VertexArray = std::make_unique<VertexArray>();
    m_VertexArray->AddVertexBuffer(*m_VertexBuffer, layout);

    m_VertexArray->UnBind();
}

void CubeMesh::Draw() const
{
    m_VertexArray->Bind();
    glDrawArrays(GL_TRIANGLES, 0, 36);
    m_VertexArray->UnBind();
}