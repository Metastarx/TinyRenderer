#include <vector>
#include <cmath>
#include <string>
#include <iostream>
#include <fstream>
#include "tgaimage.h"   //tga画图库
#include "model.h"      //模型类，主要实现模型的读取
#include "geometry.h"   //几何库，主要定义了Vec2和Vec3类型
#include "my_gl.h"

constexpr float M_PI = 3.14159265358979323846;

Mat<float, 4, 4> ModelMatrix, ViewMatrix, PerspectiveMatrix, ViewportMatrix;



class RandomShader : public IShader {
public:
    //Model& model;
    //TGAColor color = {};
    //Vec3f tri[3];  // triangle in eye coordinates

    RandomShader(Model& m) : IShader(m) {}

    virtual Vec4f vertex_clip(int face, int vert) override {
        Vec3f v = model.vert(face, vert);
        Mat<float, 4, 1> ModelPos = {
            {v.x},{v.y},{v.z},{1}
        };                       
        Mat<float, 4, 1> gl_Position = ViewMatrix * ModelPos;

        // current vertex in object coordinates
        tri[vert] = Vec3f(gl_Position(0, 0), gl_Position(1, 0), gl_Position(2, 0));


        Mat<float, 4, 1>clip = PerspectiveMatrix * gl_Position;

        return Vec4f(clip(0,0),clip(1,0),clip(2,0),clip(3,0));   // in clip coordinates
    }

    //根据传入的质心坐标，颜色，以及varying_intensity计算出当前像素的颜色
    virtual bool fragment(Vec3f bar, TGAColor& color) {
        //Vec2f uv = varying_uv * bar;
        //TGAColor c = model->diffuse(uv);
        //float intensity = varying_intensity * bar;
        //color = c * intensity;
        return false;
    }
};



int main(int argc, char** argv) {
    //定义颜色
    const TGAColor white = TGAColor(255, 255, 255, 255);
    const TGAColor red = TGAColor(255, 0, 0, 255);
    const TGAColor green = TGAColor(0, 255, 0, 255);

    constexpr int width = 800;    // output image size
    constexpr int height = 800;

    
    Vec3<float>    eye{ -2,-1,-3 }; // camera position
    Vec3<float> center{ 0,0,0 };  // camera direction
    Vec3<float>     up{ 0,1,0 };  // camera up vector


    Vec3<float> light_dir = (eye - center).normalize();

    lookat(ViewMatrix, eye, center, up); // build the ModelView   matrix
    perspective(PerspectiveMatrix,(eye - center).norm(), width,height); // build the Perspective matrix
    viewport(ViewportMatrix, width / 16, height / 16, width * 7 / 8, height * 7 / 8); // build the Viewport    matrix
    //std::cout << (eye - center).norm() << std::endl;

    //Model model("D:/Data/Project/tinyrenderer/Mytinyrender/Mytinyrender/obj/diablo3_pose/diablo3_pose.obj");
    Model model("D:/Data/Project/tinyrenderer/Mytinyrender/Mytinyrender/obj/african_head/african_head.obj");

    TGAImage image(width, height, TGAImage::RGB);
    TGAImage    zbuffer(width, height, TGAImage::GRAYSCALE);
    //std::vector<double> zbuffer;

    RandomShader shader(model);

    for (int f = 0; f < shader.model.nfaces(); f++)
    {
        

        //获取裁剪坐标系下的坐标
        Triangle clip = { 
                  shader.vertex_clip(f, 0),  // assemble the primitive
                  shader.vertex_clip(f, 1),
                  shader.vertex_clip(f, 2) };

        if (f == 0)
        {
            std::cout << clip[0].x << ' ' << clip[0].y << ' ' << clip[0].z << ' ' << clip[0].w <<std::endl;
        }
        



        Vec3f n = (shader.tri[2] - shader.tri[0]).cross(shader.tri[1] - shader.tri[0]);
        n = n.normalize();
        float intensity = n * light_dir;
        shader.color = {
            static_cast<unsigned char>(intensity * 255.f),
            static_cast<unsigned char>(intensity * 255.f),
            static_cast<unsigned char>(intensity * 255.f),
            255
        };

        rasterize(clip, shader, image,zbuffer);
    }
    image.flip_vertically();
    zbuffer.flip_vertically();

    zbuffer.write_tga_file("zbuff.tga");
    image.write_tga_file("image.tga");
    //std::cout << "asdasd" << std::endl;
}



