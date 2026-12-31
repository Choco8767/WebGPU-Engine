#include "FallbackShaders.hpp"

void CreateFallbackShaders(
    std::string &vertexShaderSource,
    std::string &fragmentShaderSource)
{
    vertexShaderSource = "struct Uniforms { mvp : mat4x4<f32> };\n"
                         "@binding(0) @group(0) var<storage, read> u_mvp : Uniforms;\n"
                         "struct VSInput {\n"
                         "  @location(0) position : vec3<f32>,\n"
                         "  @location(1) normal : vec3<f32>,\n"
                         "  @location(2) color : vec4<f32>,\n"
                         "  @location(3) texCoord : vec2<f32>,\n"
                         "};\n"
                         "struct VSOutput {\n"
                         "  @builtin(position) position : vec4<f32>,\n"
                         "  @location(0) color : vec4<f32>,\n"
                         "};\n"
                         "@vertex fn main(input : VSInput) -> VSOutput {\n"
                         "  var out : VSOutput;\n"
                         "  out.position = u_mvp.mvp * vec4<f32>(input.position, 1.0);\n"
                         "  out.color = input.color;\n"
                         "  return out;\n"
                         "}\n";

    fragmentShaderSource = "@fragment fn main("
                           "@location(0) color : vec4<f32>) "
                           "-> @location(0) vec4<f32> {\n"
                           "  return color;\n"
                           "}\n";
}
