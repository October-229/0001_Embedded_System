#ifndef __DMA_H
#define __DMA_H
//时钟开启
#define DMA_M2M_CLK()  	__HAL_RCC_DMA2_CLK_ENABLE()
//对数据流进行定义
#define DMA_M2M_STREAM	DMA2_Stream0
#define DMA_M2M_CHANNEL	DMA_CHANNEL_0
//


void DMA_M2M_CONFIG();
#endif  /*__BEEP_H*/