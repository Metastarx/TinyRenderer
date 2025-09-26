#pragma once
#include "tgaimage.h"
#include "geometry.h"
#include "model.h"



void line(int ax, int ay, int bx, int by, TGAImage& framebuffer, TGAColor color);
void lookat(Mat<float, 4, 4>& View, Vec3<float>& eye, Vec3<float>& center, Vec3<float>& up);
void perspective(Mat<float, 4, 4>& Perspective, const float f, int width, int  height);
void viewport(Mat<float, 4, 4>& Viewport, const int x, const int y, const int w, const int h);
//void init_zbuffer(const int width, const int height);

class IShader {
public :
    Model& model;
    TGAColor color = {};
    Vec3f tri[3];  // triangle in eye coordinates


    IShader(Model& m) : model(m) {}

    virtual Vec4f vertex_clip(int face, int vert ) = 0;
    virtual bool fragment(Vec3f bar, TGAColor& color) = 0;
};

using Triangle = Vec4<float>[3]; // a triangle primitive is made of three ordered points
//typedef Vec4<float> Triangle[3];
// 声明一个Triangle类型的变量
//Triangle myTriangle;
// 相当于：
//Vec4<double> myTriangle[3];


void rasterize(Triangle clip, IShader& shader, TGAImage& image, TGAImage& z_buff);