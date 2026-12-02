#include "stm32f10x.h"
#include "app_adc.h"

/*******************************************************************************  
*
* �� �� ��:void ADC_COnfig(void)
* ��������:PA6--ADC1_IN6��ʼ��
* ����˵��: 
* ���ú���: 
* ȫ�ֱ���: 
* ��    ��: ��
* ��    ��: 
* �� �� �ߣ�ʯҳҳ              ���ڣ�25-08-28
* �� �� �ߣ�                         ���ڣ�
* ��    ����
*
********************************************************************************/
void ADC_COnfig(void)
{
	ADC_InitTypeDef  ADC_InitStruct;
	GPIO_InitTypeDef GPIO_InitStruct={0};
	RCC_APB2PeriphClockCmd(ADC_RCC|ADC_GPIO_RCC,ENABLE);
	
	
	//PB1����Ϊģ������
	GPIO_InitStruct.GPIO_Mode=GPIO_Mode_AIN;
	GPIO_InitStruct.GPIO_Pin=ADC_GPIO_PIN;

	GPIO_Init(ADC_GPIO_PORT,&GPIO_InitStruct);
	
	/* ���ó�ʼ���ṹ�壬�����ͷ�ļ� */
	ADC_InitStruct.ADC_ContinuousConvMode = ADCx_ContinuousConvMode  ;
	ADC_InitStruct.ADC_DataAlign = ADCx_DataAlign ;
	ADC_InitStruct.ADC_ExternalTrigConv = ADCx_ExternalTrigConv ;
	ADC_InitStruct.ADC_Mode = ADCx_Mode ;
	ADC_InitStruct.ADC_NbrOfChannel = ADCx_NbrOfChannel ;
	ADC_InitStruct.ADC_ScanConvMode = ADCx_ScanConvMode ;
	
	ADC_Init(ADC1, &ADC_InitStruct);
	
	/* ����ADCʱ��Ϊ8��Ƶ����9M */
	RCC_ADCCLKConfig(RCC_PCLK2_Div8);
	/* ����ADCͨ��ת��˳���ʱ�� */
	ADC_RegularChannelConfig(ADCx, ADC_Channel_6, 1, ADC_SampleTime );

	/* ����Ϊת������������ж� ���ж��ж�ȡ��Ϣ */
	ADC_ITConfig(ADCx, ADC_IT_EOC,ENABLE);
	/* ����ADC������ת�� */
	ADC_Cmd(ADCx, ENABLE );
	/* ����ADCУ׼ */
	ADC_ResetCalibration(ADCx);
	/* �ȴ���ʼ����� */
	while(ADC_GetResetCalibrationStatus( ADCx))
		/* ��ʼУ׼ */
	ADC_StartCalibration(ADCx);
	/* �ȴ�У׼��� */
	while (ADC_GetCalibrationStatus(ADCx));
	
	//	//�����ж����ȼ�
	NVIC_SetPriority(ADC1_2_IRQn,2);//00 10  ��ռΪ1����ӦΪ2
	//�жϹ���ʹ��
	NVIC_EnableIRQ(ADC1_2_IRQn);
	
	/* ��������ADCת�� */
	ADC_SoftwareStartConvCmd(ADCx, ENABLE);
	
}

/*******************************************************************************  
*
* �� �� ��:void ADC1_2_IRQHandler(void)
* ��������: ADC�ж�
* ����˵��: 
* ���ú���: 
* ȫ�ֱ���: 
* ��    ��: ��
* ��    ��: 
* �� �� �ߣ�ʯҳҳ              ���ڣ�25-08-28
* �� �� �ߣ�                         ���ڣ�
* ��    ����
*
********************************************************************************/
uint16_t resurt = 0;
void ADC1_2_IRQHandler(void)
{
    /* �жϲ����ж����� */
	if(ADC_GetITStatus(ADCx, ADC_IT_EOC) == SET)
	{
		resurt=ADC_GetConversionValue(ADCx);
			/* ����жϱ�־ */
		ADC_ClearITPendingBit(ADCx, ADC_IT_EOC);
	}

}


