#ifndef __ODAS_SIGNAL_ACORR
#define __ODAS_SIGNAL_ACORR

   /**
    * \file     acorr.h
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

    #include <stdlib.h>
    #include <string.h>
    #include <stdio.h>

    //自相关对象结构体定义
    typedef struct acorrs_obj {

        unsigned int nSignals;      // 信号通道数（例如麦克风数量）
        unsigned int halfFrameSize;// 半帧长度（通常为FFT窗口大小的一半）
        float ** array;              // 二维数组，存储每个通道的自相关数据

    } acorrs_obj;

    acorrs_obj * acorrs_construct_zero(const unsigned int nSignals, const unsigned int halfFrameSize);//函数声明   创建并初始化一个全为零的自相关对象。

    void acorrs_destroy(acorrs_obj * obj);//销毁自相关对象，释放其占用的内存资源

    void acorrs_copy(acorrs_obj * dest, const acorrs_obj * src);//将一个自相关对象的数据复制到另一个对象。

    void acorrs_zero(acorrs_obj * obj);//将自相关对象的数据清零。

    void acorrs_printf(const acorrs_obj * obj);//打印自相关对象的内容，用于调试和验证。

#endif