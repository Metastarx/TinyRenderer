#ifndef __GEOMETRY_H__
#define __GEOMETRY_H__

#include <cmath>
#include <array>
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

template <class t> struct Vec2 {
	union {
		struct { t u, v; };
		struct { t x, y; };
		t raw[2];
	};
	Vec2() : u(0), v(0) {}
	Vec2(t _u, t _v) : u(_u), v(_v) {}
	inline Vec2<t> operator +(const Vec2<t>& V) const { return Vec2<t>(u + V.u, v + V.v); }
	inline Vec2<t> operator -(const Vec2<t>& V) const { return Vec2<t>(u - V.u, v - V.v); }
	inline Vec2<t> operator *(float f)          const { return Vec2<t>(u * f, v * f); }
	template <class > friend std::ostream& operator<<(std::ostream& s, Vec2<t>& v);
};

template <class t> struct Vec3 {
	union {
		struct { t x, y, z; };
		struct { t ivert, iuv, inorm; };
		t raw[3];
	};
	Vec3() : x(0), y(0), z(0) {}
	Vec3(t _x, t _y, t _z) : x(_x), y(_y), z(_z) {}

    Vec3<t> cross(const Vec3<t>& v) const {
        return Vec3<t>(
            y * v.z - z * v.y,  // x分量
            z * v.x - x * v.z,  // y分量
            x * v.y - y * v.x   // z分量
        );
    }

	inline Vec3<t> operator ^(const Vec3<t>& v) const { return Vec3<t>(y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x); }
	inline Vec3<t> operator +(const Vec3<t>& v) const { return Vec3<t>(x + v.x, y + v.y, z + v.z); }
	inline Vec3<t> operator -(const Vec3<t>& v) const { return Vec3<t>(x - v.x, y - v.y, z - v.z); }
	inline Vec3<t> operator *(float f)          const { return Vec3<t>(x * f, y * f, z * f); }
	inline t       operator *(const Vec3<t>& v) const { return x * v.x + y * v.y + z * v.z; }
	float norm() const { return std::sqrt(x * x + y * y + z * z); }
	Vec3<t>& normalize(t l = 1) { *this = (*this) * (l / norm()); return *this; }
	template <class > friend std::ostream& operator<<(std::ostream& s, Vec3<t>& v);
};




template <class t> struct Vec4 {
    union {
        struct { t x, y, z, w; };
        t raw[4];
    };
    Vec4() : x(0), y(0), z(0) ,w(0) {}
    Vec4(t _x, t _y, t _z, t _w) : x(_x), y(_y), z(_z) , w(_w) {}

    inline Vec4<t> operator /(float f)          const { return Vec4<t>(x / f, y / f, z / f,w / f); }


    //inline Vec4<t> operator ^(const Vec4<t>& v) const { return Vec4<t>(y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x); }
    //inline Vec4<t> operator +(const Vec4<t>& v) const { return Vec4<t>(x + v.x, y + v.y, z + v.z); }
    //inline Vec4<t> operator -(const Vec4<t>& v) const { return Vec4<t>(x - v.x, y - v.y, z - v.z); }
    //inline Vec4<t> operator *(float f)          const { return Vec4<t>(x * f, y * f, z * f); }
    //inline t       operator *(const Vec4<t>& v) const { return x * v.x + y * v.y + z * v.z; }
    //float norm() const { return std::sqrt(x * x + y * y + z * z); }
    //Vec4<t>& normalize(t l = 1) { *this = (*this) * (l / norm()); return *this; }
    //template <class > friend std::ostream& operator<<(std::ostream& s, Vec4<t>& v);
};







typedef Vec2<float> Vec2f;
typedef Vec2<int>   Vec2i;
typedef Vec3<float> Vec3f;
typedef Vec3<int>   Vec3i;
using Vec4f = Vec4<float>;
using Vec4i = Vec4<int>;



template <class t> std::ostream& operator<<(std::ostream& s, Vec2<t>& v) {
	s << "(" << v.x << ", " << v.y << ")\n";
	return s;
}

template <class t> std::ostream& operator<<(std::ostream& s, Vec3<t>& v) {
	s << "(" << v.x << ", " << v.y << ", " << v.z << ")\n";
	return s;
}











template <typename T, size_t Rows, size_t Cols>
class Mat {
private:
    // 这里使用具体的类型，而不是依赖模板参数T
    std::array<std::array<T, Cols>, Rows> data;

public:
    // 默认构造函数（零矩阵）
    Mat() {
        for (size_t i = 0; i < Rows; ++i) {
            for (size_t j = 0; j < Cols; ++j) {
                data[i][j] = T(0);
            }
        }
    }

    // 初始化列表构造函数
    Mat(std::initializer_list<std::initializer_list<T>> init) {
        if (init.size() != Rows) {
            throw std::invalid_argument("Invalid number of rows");
        }

        size_t i = 0;
        for (const auto& row : init) {
            if (row.size() != Cols) {
                throw std::invalid_argument("Invalid number of columns");
            }
            size_t j = 0;
            for (const auto& val : row) {
                data[i][j] = val;
                ++j;
            }
            ++i;
        }
    }

    // 获取元素
    T& operator()(size_t row, size_t col) {
        if (row >= Rows || col >= Cols) {
            throw std::out_of_range("Matrix index out of range");
        }
        return data[row][col];
    }

    const T& operator()(size_t row, size_t col) const {
        if (row >= Rows || col >= Cols) {
            throw std::out_of_range("Matrix index out of range");
        }
        return data[row][col];
    }

    // 矩阵加法
    Mat operator+(const Mat& other) const {
        Mat result;
        for (size_t i = 0; i < Rows; ++i) {
            for (size_t j = 0; j < Cols; ++j) {
                result(i, j) = data[i][j] + other(i, j);
            }
        }
        return result;
    }

    Mat operator/(const double other) const {
        Mat result;
        for (size_t i = 0; i < Rows; ++i) {
            for (size_t j = 0; j < Cols; ++j) {
                result(i, j) = data[i][j] / other;
            }
        }
        return result;
    }

    // 矩阵减法
    Mat operator-(const Mat& other) const {
        Mat result;
        for (size_t i = 0; i < Rows; ++i) {
            for (size_t j = 0; j < Cols; ++j) {
                result(i, j) = data[i][j] - other(i, j);
            }
        }
        return result;
    }

    // 矩阵标量乘法
    Mat operator*(T scalar) const {
        Mat result;
        for (size_t i = 0; i < Rows; ++i) {
            for (size_t j = 0; j < Cols; ++j) {
                result(i, j) = data[i][j] * scalar;
            }
        }
        return result;
    }


    //Mat<T, Rows, 1> operator*(const Vec4f& other) const {
    //    static_assert(Cols == 4, "Matrix must have 4 columns to multiply with Vec4f");

    //    Mat<T, Rows, 1> result;
    //    for (size_t i = 0; i < Rows; ++i) {
    //        result(i, 0) = data[i][0] * other.x +
    //            data[i][1] * other.y +
    //            data[i][2] * other.z +
    //            data[i][3] * other.w;
    //    }
    //    return result;
    //}


    // 矩阵乘法
    template <size_t OtherCols>
    Mat<T, Rows, OtherCols> operator*(const Mat<T, Cols, OtherCols>& other) const {
        Mat<T, Rows, OtherCols> result;
        for (size_t i = 0; i < Rows; ++i) {
            for (size_t j = 0; j < OtherCols; ++j) {
                T sum = T(0);
                for (size_t k = 0; k < Cols; ++k) {
                    sum += data[i][k] * other(k, j);
                }
                result(i, j) = sum;
            }
        }
        return result;
    }

    // 转置
    Mat<T, Cols, Rows> transpose() const {
        Mat<T, Cols, Rows> result;
        for (size_t i = 0; i < Rows; ++i) {
            for (size_t j = 0; j < Cols; ++j) {
                result(j, i) = data[i][j];
            }
        }
        return result;
    }

    // 单位矩阵（静态方法）
    static Mat identity() {
        static_assert(Rows == Cols, "Identity matrix must be square");
        Mat result;
        for (size_t i = 0; i < Rows; ++i) {
            result(i, i) = T(1);
        }
        return result;
    }

    // 输出矩阵
    friend std::ostream& operator<<(std::ostream& os, const Mat& mat) {
        for (size_t i = 0; i < Rows; ++i) {
            os << "[ ";
            for (size_t j = 0; j < Cols; ++j) {
                os << mat(i, j) << " ";
            }
            os << "]" << std::endl;
        }
        return os;
    }
};



#endif //__GEOMETRY_H__