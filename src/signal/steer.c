   
   /**
    * \file     steer.c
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
    
    #include <signal/steer.h>// 引入波束成形权重管理模块头文件

    // 创建并初始化全零的波束权重对象（核心构造函数）
    steers_obj * steers_construct_zero(、
        const unsigned int halfFrameSize,  // 频域帧半长（FFT点数/2，用于频域波束成形）
        const unsigned int nSeps,            // 波束分隔数（如声源数或波束方向数）
        const unsigned int nChannels) {      // 音频通道数（麦克风数量）

        steers_obj * obj;
        unsigned int iSep;
        // 分配主结构体内存（管理波束权重元数据）
        obj = (steers_obj *) malloc(sizeof(steers_obj));
        // 初始化元数据
        obj->nSeps = nSeps;// 设置波束分隔数
        obj->nChannels = nChannels;// 设置音频通道数
        obj->halfFrameSize = halfFrameSize;// 设置频域帧半长
        
        // 分配二维指针数组（nSeps行，每个分隔对应一组频域权重）
        obj->array = (float **) malloc(sizeof(float *) * obj->nSeps);
        
         // 为每个分隔分配复数权重数组（频域×通道×实部虚部）
        for (iSep = 0; iSep < obj->nSeps; iSep++) {
            // 单分隔的权重数组：halfFrameSize×nChannels×2（实部+虚部）
            obj->array[iSep] = (float *) malloc(sizeof(float) * obj->halfFrameSize * obj->nChannels * 2);
            memset(obj->array[iSep], 0x00, sizeof(float) * obj->halfFrameSize * obj->nChannels * 2);// 清零初始化（默认所有频点的权重为0+0i）

        }

        return obj;

    }
    // 销毁波束权重对象（严格内存释放顺序）
    void steers_destroy(steers_obj * obj) {

        unsigned int iSep;

        for (iSep = 0; iSep < obj->nSeps; iSep++) {

            free((void *) obj->array[iSep]);

        }

        free((void *) obj->array);
        free((void *) obj);

    }
    // 深拷贝波束权重对象（要求目标已预分配内存）
    void steers_copy(steers_obj * dest, const steers_obj * src) {

        unsigned int iSep;

        for (iSep = 0; iSep < src->nSeps; iSep++) {
            memcpy(dest->array[iSep], src->array[iSep], src->halfFrameSize * src->nChannels * 2 * sizeof(float));
        }        

    }
    // 格式化打印波束权重数据（调试用，按分隔/频点/通道分行输出）
    void steers_printf(const steers_obj * obj) {

        unsigned int iBin;
        unsigned int iSep;
        unsigned int iChannel;

        float real;
        float imag;
         // 遍历所有分隔、频点、通道
        for (iSep = 0; iSep < obj->nSeps; iSep++) {

            printf("\nSource index: %u\n",iSep);

            for (iBin = 0; iBin < obj->halfFrameSize; iBin++) {

                printf("(%03u): ",iBin);

                for (iChannel = 0; iChannel < obj->nChannels; iChannel++) {

                    real = obj->array[iSep][iBin * obj->nChannels * 2 + iChannel * 2 + 0];
                    imag = obj->array[iSep][iBin * obj->nChannels * 2 + iChannel * 2 + 1];

                    printf("(%+1.2f + %1.2fi) ", real, imag);

                }

                printf("\n");

            }

        }
        
    }
