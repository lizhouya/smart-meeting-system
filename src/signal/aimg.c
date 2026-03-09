
   /**
    * \file     aimg.c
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
    
    #include <signal/aimg.h>// 引入自定义头文件，声明aimg_obj结构体及操作接口

    // 创建并初始化全零的音频图像对象（用于存储时域/频域信号块）
    aimg_obj * aimg_construct_zero(const unsigned int aimgSize) {

        aimg_obj * obj;// 声明对象指针

        // 核心内存分配（实时系统关键操作）
        obj = (aimg_obj *) malloc(sizeof(aimg_obj)); // 分配对象控制结构体（包含元数据）

        obj->aimgSize = aimgSize;// 设置音频块长度（如1024点FFT窗口）
        obj->array = (float *) malloc(sizeof(float) * aimgSize);// 分配信号数据缓冲区
        memset(obj->array, 0x00, aimgSize * sizeof(float));    // 清零初始化（避免噪声干扰）   

        return obj;// 返回初始化完成的音频数据容器

    }

    // 安全销毁音频图像对象（遵循ODAS内存管理规范）
    void aimg_destroy(aimg_obj * obj) {

        free((void *) obj->array);// 先释放数据缓冲区（子资源）
        free((void *) obj);         // 再释放控制结构体（父资源）

    }

    // 调试专用数据打印（支持波形可视化
    void aimg_printf(const aimg_obj * obj) {

        unsigned int iSignal; // 信号通道索引（如麦克风阵列中的麦克风编号）
        unsigned int iSample;// 采样点索引

        // 分块打印信号波形（每行16个采样点）
        for (iSample = 0; iSample < obj->aimgSize; iSample++) {

            printf("%+1.5f ",obj->array[iSample]);// 带符号5位小数精度

            // 格式化换行（模拟示波器显示效果）
            if ((((iSample+1) % 16) == 0) && ((iSample+1)!=obj->aimgSize)) {
                printf("\n");// 每16点换行
            }

        }

        printf("\n");// 结束符

    }
