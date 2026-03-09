
    /**
    * \file     asrc_hops.c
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


    // 包含自定义头文件，定义asrc_hops_obj结构体及相关配置
    #include <asource/asrc_hops.h>
/*-------------------------------------------------------
  音频源对象构造函数
  参数：
    src_hops_config - 音频源硬件配置
    msg_hops_config - 消息管道配置
-------------------------------------------------------*/
    asrc_hops_obj * asrc_hops_construct(const src_hops_cfg * src_hops_config, const msg_hops_cfg * msg_hops_config) {

        asrc_hops_obj * obj;// 声明音频源对象指针

        // 分配内存空间（对象大小由结构体定义决定）
        obj = (asrc_hops_obj *) malloc(sizeof(asrc_hops_obj));
        
        obj->src_hops = src_hops_construct(src_hops_config, msg_hops_config); // 初始化底层音频源（具体硬件驱动，如USB麦克风阵列）
        obj->out = (amsg_hops_obj *) NULL;// 初始化输出管道为NULL（等待后续连接）

        // 创建专用采集线程，绑定线程函数asrc_hops_thread
        // 将当前对象指针作为参数传递给线程
        obj->thread = thread_construct(&asrc_hops_thread, (void *) obj);

        return obj;// 返回构建完成的对象

    }

/*-------------------------------------------------------
  音频源对象析构函数
  参数：
    obj - 待销毁的音频源对象
-------------------------------------------------------*/
    void asrc_hops_destroy(asrc_hops_obj * obj) {

        src_hops_destroy(obj->src_hops);// 销毁底层音频源硬件驱动
        thread_destroy(obj->thread);// 终止并回收采集线程资源

        free((void *) obj);// 释放对象内存

    }

    /*-------------------------------------------------------
  连接输出消息管道
  参数：
    obj - 音频源对象
    out - 要连接的下游消息管道对象
-------------------------------------------------------*/
    void asrc_hops_connect(asrc_hops_obj * obj, amsg_hops_obj * out) {

        obj->out = out;// 将输出指针指向下游模块的消息管道

    }

    /*-------------------------------------------------------
  断开输出消息管道连接
-------------------------------------------------------*/
    void asrc_hops_disconnect(asrc_hops_obj * obj) {

        obj->out = (amsg_hops_obj *) NULL;// 重置输出管道指针

    }

    /*-------------------------------------------------------
  音频采集线程函数（核心逻辑）
  参数：
    ptr - 传入的音频源对象指针
-------------------------------------------------------*/
    void * asrc_hops_thread(void * ptr) {

        asrc_hops_obj * obj;// 音频源对象
        msg_hops_obj * msg_hops_out;// 消息缓存指针
        int rtnValue; // 操作返回值

        obj = (asrc_hops_obj *) ptr;// 转换类型获取对象

        // Open the source
        src_hops_open(obj->src_hops);// 步骤1：打开物理音频设备

    // 主采集循环
        while(1) {

            // Pop a message, process, and push back
            msg_hops_out = amsg_hops_empty_pop(obj->out);// 从消息池获取空缓存（内存预分配避免实时分配开销）
            src_hops_connect(obj->src_hops, msg_hops_out);// 将缓存绑定到音频源（准备填充数据）
            
            // 核心操作：执行音频采集（填充缓存）
        // 返回-1表示采集结束，0表示正常
            rtnValue = src_hops_process(obj->src_hops);

            src_hops_disconnect(obj->src_hops);// 解除缓存绑定
            amsg_hops_filled_push(obj->out, msg_hops_out); // 将填充完成的缓存推送给下游模块

            // If this is the last frame, rtnValue = -1
            // 终止条件1：最后帧标记
            if (rtnValue == -1) {
                break;
            }

            // Some other process may ask to stop the thread
            // 终止条件2：外部停止请求（如用户中断）
            if (thread_askedToStop(obj->thread) == 1) {
                break;
            }

        }

        // Close the source
        // 步骤2：关闭物理音频设备
        src_hops_close(obj->src_hops);

        // Send the "0" message, that kills all connected threads
         // 步骤3：发送零消息（系统级终止信号）
        // that will consume this message
        msg_hops_out = amsg_hops_empty_pop(obj->out);
        msg_hops_zero(msg_hops_out);// 写入终止标记
        amsg_hops_filled_push(obj->out, msg_hops_out);// 传播终止信号

        // 线程退出（C99要求返回void*）
    }
