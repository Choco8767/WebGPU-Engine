#include "Pipeline.hpp"

#include "Graphics/Helpers/WGPUHelpers.hpp"

namespace Engine::Graphics {

Pipeline::Pipeline(WGPUDevice device, WGPUPipelineLayout layout,
    WGPUShaderModule vertexShaderModule, WGPUShaderModule fragmentShaderModule)
{
    WGPUVertexAttribute positionAttribute {};
    positionAttribute.format = WGPUVertexFormat_Float32x3;
    positionAttribute.shaderLocation = 0;

    WGPUVertexAttribute normalAttribute {};
    normalAttribute.format = WGPUVertexFormat_Float32x3;
    normalAttribute.offset = 12;
    normalAttribute.shaderLocation = 1;

    WGPUVertexAttribute colorAttribute {};
    colorAttribute.format = WGPUVertexFormat_Float32x4;
    colorAttribute.offset = 24;
    colorAttribute.shaderLocation = 2;

    WGPUVertexAttribute texCoordAttribute {};
    texCoordAttribute.format = WGPUVertexFormat_Float32x2;
    texCoordAttribute.offset = 40;
    texCoordAttribute.shaderLocation = 3;

    WGPUVertexAttribute vertexAttributes[] = {
        positionAttribute, normalAttribute, colorAttribute, texCoordAttribute
    };

    WGPUVertexBufferLayout vertexBufferLayout {};
    vertexBufferLayout.arrayStride = 48;
    vertexBufferLayout.stepMode = WGPUVertexStepMode_Vertex;
    vertexBufferLayout.attributeCount = 4;
    vertexBufferLayout.attributes = vertexAttributes;

    WGPUBlendState blendState {};
    blendState.color.srcFactor = WGPUBlendFactor_SrcAlpha;
    blendState.color.dstFactor = WGPUBlendFactor_OneMinusSrcAlpha;
    blendState.color.operation = WGPUBlendOperation_Add;
    blendState.alpha.srcFactor = WGPUBlendFactor_One;
    blendState.alpha.dstFactor = WGPUBlendFactor_Zero;
    blendState.alpha.operation = WGPUBlendOperation_Add;

    WGPUColorTargetState colorTarget {};
    colorTarget.format = WGPUTextureFormat_BGRA8Unorm;
    colorTarget.blend = &blendState;
    colorTarget.writeMask = WGPUColorWriteMask_All;

    WGPUFragmentState fragmentState {};
    fragmentState.module = fragmentShaderModule;
    fragmentState.entryPoint = StringViewToWGPUStringView("main");
    fragmentState.targetCount = 1;
    fragmentState.targets = &colorTarget;

    WGPUDepthStencilState depthStencil {};
    depthStencil.format = WGPUTextureFormat_Depth24Plus;
    depthStencil.depthWriteEnabled = WGPUOptionalBool_True;
    depthStencil.depthCompare = WGPUCompareFunction_Less;
    depthStencil.stencilFront.compare = WGPUCompareFunction_Always;
    depthStencil.stencilBack.compare = WGPUCompareFunction_Always;

    WGPURenderPipelineDescriptor descriptor {};
    descriptor.label = StringViewToWGPUStringView("Cube RenderPipeline");
    descriptor.layout = layout;
    descriptor.vertex.module = vertexShaderModule;
    descriptor.vertex.entryPoint = StringViewToWGPUStringView("main");
    descriptor.vertex.bufferCount = 1;
    descriptor.vertex.buffers = &vertexBufferLayout;
    descriptor.primitive.topology = WGPUPrimitiveTopology_TriangleList;
    descriptor.primitive.frontFace = WGPUFrontFace_CCW;
    descriptor.primitive.cullMode = WGPUCullMode_Back;
    descriptor.fragment = &fragmentState;
    descriptor.depthStencil = &depthStencil;
    descriptor.multisample.count = 1;
    descriptor.multisample.mask = ~0u;

    m_handle = wgpuDeviceCreateRenderPipeline(device, &descriptor);
}

Pipeline::~Pipeline()
{
    Destroy();
}

Pipeline::Pipeline(Pipeline &&other) noexcept
    : m_handle(other.m_handle)
{
    other.m_handle = nullptr;
}

Pipeline &Pipeline::operator=(Pipeline &&other) noexcept
{
    if (this != &other) {
        Destroy();
        m_handle = other.m_handle;
        other.m_handle = nullptr;
    }
    return *this;
}

void Pipeline::Destroy()
{
    if (m_handle) {
        wgpuRenderPipelineRelease(m_handle);
        m_handle = nullptr;
    }
}

}
