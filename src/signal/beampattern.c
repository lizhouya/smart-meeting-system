
   /**
    * \file     beampattern.c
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
    
    #include <signal/beampattern.h>引入自定义头文件，声明 beampatterns_obj 结构体及相关函数，确保代码模块化与接口统一。

    //构造函数 beampatterns_construct_zero
    beampatterns_obj * beampatterns_construct_zero(const unsigned int nChannels, const unsigned int nThetas) {

        beampatterns_obj * obj;

        // 分配主结构体内存（包含波束成形参数元数据）
        obj = (beampatterns_obj *) malloc(sizeof(beampatterns_obj));

        // 初始化元数据
        obj->nChannels = nChannels;// 通道数（如麦克风阵列的麦克风数量）
        obj->nThetas = nThetas;// 角度分辨率（如360度分为180个角度步长）
        
        // 分配并初始化角度范围参数
        obj->minThetas = (float *) malloc(sizeof(float) * nChannels);// 每个通道的最小扫描角度（弧度）
        memset(obj->minThetas, 0x00, sizeof(float) * nChannels);// 清零初始化

        obj->maxThetas = (float *) malloc(sizeof(float) * nChannels);// 每个通道的最大扫描角度（弧度）
        memset(obj->maxThetas, 0x00, sizeof(float) * nChannels);// 清零初始化

        obj->deltaThetas = (float *) malloc(sizeof(float) * nChannels);// 每个通道的角度步长（弧度
        memset(obj->deltaThetas, 0x00, sizeof(float) * nChannels);// 清零初始化
        
        obj->gains = (float *) malloc(sizeof(float) * nThetas * nChannels); // 存储每个通道在各角度的增益值
        memset(obj->gains, 0x00, sizeof(float) * nThetas * nChannels);// 清零初始化（默认无增益）

        return obj;// 返回初始化完成的波束模式对象

    }

    void beampatterns_destroy(beampatterns_obj * obj) {     // 逆序释放所有子资源

        free((void *) obj->minThetas);// 释放最小角度数组
        free((void *) obj->maxThetas);// 释放最大角度数组
        free((void *) obj->deltaThetas);// 释放角度步长数组
        free((void *) obj->gains); // 释放增益矩阵
        free((void *) obj); // 释放主结构体

    }

    void beampatterns_printf(const beampatterns_obj * obj) {

        unsigned int iChannel;
        unsigned int iTheta;// 遍历所有通道和角度

        for (iChannel = 0; iChannel < obj->nChannels; iChannel++) {

            for (iTheta = 0; iTheta < obj->nThetas; iTheta++) {
                 // 格式化打印增益值（通道编号、角度编号、增益值）

                printf("(%02u,%04u): %1.3f\n", iChannel, iTheta, obj->gains[obj->nThetas * iChannel + iTheta]); // 一维索引转二维

            }

        }

    }
