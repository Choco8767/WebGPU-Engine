struct Uniforms {
    mvp : mat4x4<f32>,
};

@binding(0) @group(0) var<storage, read> u_mvp : Uniforms;

struct VSInput {
    @location(0) position : vec3<f32>,
    @location(1) normal : vec3<f32>,
    @location(2) color : vec4<f32>,
    @location(3) texCoord : vec2<f32>,
};

struct VSOutput {
    @builtin(position) position : vec4<f32>,
    @location(0) color : vec4<f32>,
};

@vertex
fn main(input : VSInput) -> VSOutput {
    var out : VSOutput;
    out.position = u_mvp.mvp * vec4<f32>(input.position, 1.0);
    out.color = input.color;
    return out;
}
