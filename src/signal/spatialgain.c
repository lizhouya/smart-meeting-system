   
   /**
    * \file     spatialgain.c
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
    
    #include <signal/spatialgain.h>// 引入空间增益管理模块头文件

    // 创建并初始化全零的空间增益容器（核心构造函数）
    spatialgains_obj * spatialgains_construct_zero(const unsigned int nChannels, const unsigned int nPoints) {
                                                                        // 音频通道数（如麦克风数量）        // 空间采样点数（如波束成形方向数）
        spatialgains_obj * obj;
         // 分配主结构体内存（管理空间增益元数据）
        obj = (spatialgains_obj *) malloc(sizeof(spatialgains_obj));
         // 初始化元数据
        obj->nChannels = nChannels; // 设置音频通道数
        obj->nPoints = nPoints;     // 设置空间采样点数

        // 分配二维增益数组（扁平化存储：nPoints行×nChannels列）
        obj->array = (float *) malloc(sizeof(float) * nChannels * nPoints);
        memset(obj->array, 0x00, sizeof(float) * nChannels * nPoints);// 清零初始化（默认所有增益为0）

        return obj;

    }

    // 深拷贝空间增益容器（生成完全独立的数据副本）
    spatialgains_obj * spatialgains_clone(const spatialgains_obj * obj) {

        spatialgains_obj * clone;

        // 分配新结构体内存并复制元数据
        clone = (spatialgains_obj *) malloc(sizeof(spatialgains_obj));

        clone->nChannels = obj->nChannels;// 复制通道数
        clone->nPoints = obj->nPoints;// 复制空间点数

        // 分配并拷贝增益数据（内存级复制确保隔离性）
        clone->array = (float *) malloc(sizeof(float) * obj->nChannels * obj->nPoints);
        memcpy(clone->array, obj->array, sizeof(float) * obj->nChannels * obj->nPoints);

        return clone;

    }

    // 销毁空间增益容器（严格内存释放顺序）
    void spatialgains_destroy(spatialgains_obj * obj) {

        free((void *) obj->array);// 释放增益数组内存
        free((void *) obj);// 释放主结构体内存

    }
    // 格式化打印空间增益数据（调试用，按空间点分行输出）
    void spatialgains_printf(const spatialgains_obj * obj) {

        unsigned int iPoint;
        unsigned int iChannel;
        // 遍历所有空间点
        for (iPoint = 0; iPoint < obj->nPoints; iPoint++) {

            printf("(%04u): ",iPoint);

            for (iChannel = 0; iChannel < obj->nChannels; iChannel++) {

                printf("%1.2f ",obj->array[iPoint * obj->nChannels + iChannel]);

            }

            printf("\n");

        }

    }
