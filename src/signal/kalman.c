   
   /**
    * \file     kalman.c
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

    #include <signal/kalman.h> // 引入卡尔曼滤波模块头文件
    
    // 创建并初始化全零的卡尔曼滤波器对象（核心构造函数）
    kalman_obj * kalman_construct_zero(void) {

        kalman_obj * obj;
         // 分配主结构体内存（管理卡尔曼滤波核心参数）
        obj = (kalman_obj *) malloc(sizeof(kalman_obj));
        // 初始化状态向量和协方差矩阵（全零初始化）
        obj->x_lm1lm1 = matrix_construct_zero(6,1);// k-1时刻的后验状态估计（6维列向量）
        obj->x_llm1 = matrix_construct_zero(6,1);// k时刻的预测状态估计（6维列向量）
        obj->P_lm1lm1 = matrix_construct_zero(6,6);// k-1时刻的后验协方差矩阵（6×6矩阵）
        obj->P_llm1 = matrix_construct_zero(6,6);// k时刻的预测协方差矩阵（6×6矩阵）

        return obj;

    }
    // 销毁卡尔曼滤波器对象（严格内存释放顺序）
    void kalman_destroy(kalman_obj * obj) {
        // 依次释放矩阵内存
        matrix_destroy(obj->x_lm1lm1);// 销毁后验状态向量
        matrix_destroy(obj->x_llm1);// 销毁预测状态向量
        matrix_destroy(obj->P_lm1lm1);// 销毁后验协方差矩阵
        matrix_destroy(obj->P_llm1);// 销毁预测协方差矩阵

        free((void *) obj);// 释放主结构体内存

    }
