
   /**
    * \file     acorr.c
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

    #include <signal/acorr.h>

    //构造函数 acorrs_construct_zero
    // 创建并初始化一个全零的自相关对象（多通道信号处理）
    acorrs_obj * acorrs_construct_zero(const unsigned int nSignals, const unsigned int halfFrameSize) {

        acorrs_obj * obj;
        unsigned int iSignal;

        obj = (acorrs_obj *) malloc(sizeof(acorrs_obj));  // 分配主结构体内存

        // 初始化元数据
        obj->nSignals = nSignals;// 信号通道数（例如麦克风阵列的麦克风数量）
        obj->halfFrameSize = halfFrameSize;// 半帧长度（通常对应FFT窗口大小/2）

        obj->array = (float **) malloc(sizeof(float *) * nSignals);// 分配二级指针数组（每个指针对应一个信号通道）

        // 为每个信号通道分配内存空间
        for (iSignal = 0; iSignal < nSignals; iSignal++) {

            obj->array[iSignal] = (float *) malloc(sizeof(float) * halfFrameSize);

        }


        return obj;// 返回初始化完成的多通道容器

    }

        // 安全销毁自相关对象（反向初始化顺序释放内存）
    void acorrs_destroy(acorrs_obj * obj) {

        unsigned int iSignal;

        // 逐通道释放数据内存
        for (iSignal = 0; iSignal < obj->nSignals; iSignal++) {

            free((void *) obj->array[iSignal]);// 释放单个通道数据缓冲区

        }

        free((void *) obj->array);// 释放二级指针数组

        free((void *) obj);// 释放主结构体

    }

    // 深拷贝自相关数据（要求目标对象已预先分配相同结构）
    void acorrs_copy(acorrs_obj * dest, const acorrs_obj * src) {

        unsigned int iSignal;

        // 逐通道内存拷贝（使用memcpy高效复制连续内存块）
        for (iSignal = 0; iSignal < src->nSignals; iSignal++) {

            memcpy(dest->array[iSignal],// 目标地址
                src->array[iSignal], // 源地址
                sizeof(float) * src->halfFrameSize);// 数据块大小

        }

    }

    // 批量清零数据缓冲区（用于算法初始化或复位）
    void acorrs_zero(acorrs_obj * obj) {

        unsigned int iSignal;

        // 逐通道内存置零（比循环赋值更高效）
        for (iSignal = 0; iSignal < obj->nSignals; iSignal++) {

            memset(obj->array[iSignal], // 目标地址
                 0x00, // 填充值（全零）
                 sizeof(float) * obj->halfFrameSize);// 填充长度

        }

    }

    // 格式化打印自相关数据（调试专用）
    void acorrs_printf(const acorrs_obj * obj) {

        unsigned int iSignal;
        unsigned int iSample;

        // 遍历所有信号通道
        for (iSignal = 0; iSignal < obj->nSignals; iSignal++) {

             // 打印通道头（4位编号补零显示）
            printf("(%04u): ",iSignal);// 例如：0001, 0002...

            // 遍历当前通道的每个采样点
            for (iSample = 0; iSample < obj->halfFrameSize; iSample++) {

                // 打印带符号的浮点数值（固定5位小数）
                printf("%+1.5f ",obj->array[iSignal][iSample]);

                  // 每16个采样点换行（增强可读性）
                if ((((iSample+1) % 16) == 0) && ((iSample+1)!=obj->halfFrameSize)) {
                    printf("\n        ");// 8空格缩进对齐
                }

            }

            printf("\n");// 结束当前通道输出

        }

    }
