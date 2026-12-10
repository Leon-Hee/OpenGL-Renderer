#pragma once
#include "../Core/GLInclude.h"
#include "VertexArray.h"
#include "VertexBuffer.h"
#include "VertexBufferLayout.h"

#include <memory>

class CubeMesh
{
private:
    std::unique_ptr<VertexBuffer> m_VertexBuffer;
    std::unique_ptr<VertexArray> m_VertexArray;

public:
    CubeMesh();
    ~CubeMesh() = default;

    void Draw() const;
};