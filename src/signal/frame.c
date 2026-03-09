
   /**
    * \file     frame.c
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
    
    #include <signal/frame.h>// 引入帧处理模块头文件

    // 创建并初始化全零的多通道帧数据容器（核心构造函数）
    frames_obj * frames_construct_zero(const unsigned int nSignals, const unsigned int frameSize) {
                                        // 信号通道数（如麦克风阵列的通道数）           // 单帧的采样点数（如512点/帧）
        frames_obj * obj;
        unsigned int iSignal;

        // 分配主结构体内存（管理帧数据元数据） 
        obj = (frames_obj *) malloc(sizeof(frames_obj));

         // 初始化元数据
        obj->nSignals = nSignals;// 设置通道数
        obj->frameSize = frameSize; // 设置单帧长度

         // 分配二维数组存储空间（每个通道独立分配内存）
        obj->array = (float **) malloc(sizeof(float *) * nSignals);
        // 为每个通道分配内存并清零初始化
        for (iSignal = 0; iSignal < nSignals; iSignal++) {
            obj->array[iSignal] = (float *) malloc(sizeof(float) * frameSize);
            memset(obj->array[iSignal], 0x00, frameSize * sizeof(float)); // 清零防止噪声干扰
        }

        return obj;// 返回初始化完成的帧数据容器

    }
    // 深拷贝帧数据容器（用于状态保存或多线程安全操作）
    frames_obj * frames_clone(const frames_obj * obj) {

        frames_obj * clone;
        unsigned int iSignal;

        clone = (frames_obj *) malloc(sizeof(frames_obj));

        clone->nSignals = obj->nSignals;
        clone->frameSize = obj->frameSize;
        // 分配并逐通道拷贝数据
        clone->array = (float **) malloc(sizeof(float *) * obj->nSignals);
        for (iSignal = 0; iSignal < obj->nSignals; iSignal++) {
            clone->array[iSignal] = (float *) malloc(sizeof(float) * obj->frameSize);
            memcpy(clone->array[iSignal], obj->array[iSignal], obj->frameSize * sizeof(float));
        }

        return clone;// 返回完全独立的副本

    }
    // 销毁帧数据容器（严格逆序释放内存）
    void frames_destroy(frames_obj * obj) {

        unsigned int iSignal;
        // 先释放每个通道的内存
        for (iSignal = 0; iSignal < obj->nSignals; iSignal++) {
            free((void *) obj->array[iSignal]);
        }
    	free((void *) obj->array);

        free((void *) obj);

    }
    // 格式化打印帧数据（调试用，按通道和采样点输出）
    void frames_printf(const frames_obj * obj) {

        unsigned int iSignal;
        unsigned int iSample;
        // 遍历所有通道和采样点
        for (iSignal = 0; iSignal < obj->nSignals; iSignal++) {

            printf("(%04u): ",iSignal);

            for (iSample = 0; iSample < obj->frameSize; iSample++) {

                printf("%+1.5f ",obj->array[iSignal][iSample]);

                if ((((iSample+1) % 16) == 0) && ((iSample+1)!=obj->frameSize)) {
                    printf("\n        ");
                }

            }

            printf("\n");

        }

    }
