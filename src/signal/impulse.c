   
   /**
    * \file     impulse.c
    * \author   François Grondin <francois.grondin2@usherbrooke.ca>
    * \version  2.0
    * \date     2018-03-18
    * \copyright
    *
    * Permission is hereby granted, free of charge, to any person obtaining
    * a copy of this software and associated documentation files (the
    * "Software"), to deal in the Software without restriction, including
    * without limitation the rights to use, copy, modify, merge, publish,
    * distribute, sublicense, and/or sell copies of the Software, and to
    * permit persons to whom the Software is furnished to do so, subject to
    * the following conditions:
    *
    * The above copyright notice and this permission notice shall be
    * included in all copies or substantial portions of the Software.
    *
    * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
    * EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
    * MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND
    * NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE
    * LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION
    * OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION
    * WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
    *
    */
    
    #include "impulse.h"// 引入脉冲响应处理模块头文件

    // 创建并初始化全零的脉冲响应对象（核心构造函数）
    impulse_obj * impulse_construct(const unsigned int nCoefficients) {// 脉冲响应系数数量（决定FIR滤波器长度）

        impulse_obj * obj;

        // 分配脉冲响应对象的主结构体内存
        obj = (impulse_obj *) malloc(sizeof(impulse_obj));

        // 初始化元数据：设置滤波器系数数量
        obj->nCoefficients = nCoefficients;
        obj->array = (float *) malloc(sizeof(float) * nCoefficients);// 分配滤波器系数数组内存（存储FIR滤波器抽头权重）
        memset(obj->array, 0x00, sizeof(float) * nCoefficients);// 清零初始化系数（默认初始状态为全零滤波器）

        return obj;

    }

    // 销毁脉冲响应对象（严格内存释放顺序）
    void impulse_destroy(impulse_obj * obj) {

        free((void *) obj->array);
        free((void *) obj);

    }