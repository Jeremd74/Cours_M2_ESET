################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../ThirdParty/FreeRTOS/portable/GCC/ARM_CM4F/port.c 

OBJS += \
./ThirdParty/FreeRTOS/portable/GCC/ARM_CM4F/port.o 

C_DEPS += \
./ThirdParty/FreeRTOS/portable/GCC/ARM_CM4F/port.d 


# Each subdirectory must supply rules for building sources it contributes
ThirdParty/FreeRTOS/portable/GCC/ARM_CM4F/%.o ThirdParty/FreeRTOS/portable/GCC/ARM_CM4F/%.su ThirdParty/FreeRTOS/portable/GCC/ARM_CM4F/%.cyclo: ../ThirdParty/FreeRTOS/portable/GCC/ARM_CM4F/%.c ThirdParty/FreeRTOS/portable/GCC/ARM_CM4F/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F4 -DSTM32F446RETx -c -I../Inc -I"C:/Users/Jerem/Documents/GitHub/Cours_M2_ESET/ETRS903_RTOS/STM32F446_FreeRTOS_Template/Drivers" -I"C:/Users/Jerem/Documents/GitHub/Cours_M2_ESET/ETRS903_RTOS/STM32F446_FreeRTOS_Template/Src" -I"C:/Users/Jerem/Documents/GitHub/Cours_M2_ESET/ETRS903_RTOS/STM32F446_FreeRTOS_Template/Drivers/CMSIS/Device/ST/STM32F4xx" -I"C:/Users/Jerem/Documents/GitHub/Cours_M2_ESET/ETRS903_RTOS/STM32F446_FreeRTOS_Template/Drivers/CMSIS/Device/ST/STM32F4xx/Include" -I"C:/Users/Jerem/Documents/GitHub/Cours_M2_ESET/ETRS903_RTOS/STM32F446_FreeRTOS_Template/Drivers/CMSIS/Include" -I"C:/Users/Jerem/Documents/GitHub/Cours_M2_ESET/ETRS903_RTOS/STM32F446_FreeRTOS_Template/ThirdParty" -I"C:/Users/Jerem/Documents/GitHub/Cours_M2_ESET/ETRS903_RTOS/STM32F446_FreeRTOS_Template/ThirdParty/FreeRTOS" -I"C:/Users/Jerem/Documents/GitHub/Cours_M2_ESET/ETRS903_RTOS/STM32F446_FreeRTOS_Template/ThirdParty/FreeRTOS/portable/GCC/ARM_CM4F" -I"C:/Users/Jerem/Documents/GitHub/Cours_M2_ESET/ETRS903_RTOS/STM32F446_FreeRTOS_Template/ThirdParty/FreeRTOS/include" -I"C:/Users/Jerem/Documents/GitHub/Cours_M2_ESET/ETRS903_RTOS/STM32F446_FreeRTOS_Template/ThirdParty/tracealyzer/Inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-ThirdParty-2f-FreeRTOS-2f-portable-2f-GCC-2f-ARM_CM4F

clean-ThirdParty-2f-FreeRTOS-2f-portable-2f-GCC-2f-ARM_CM4F:
	-$(RM) ./ThirdParty/FreeRTOS/portable/GCC/ARM_CM4F/port.cyclo ./ThirdParty/FreeRTOS/portable/GCC/ARM_CM4F/port.d ./ThirdParty/FreeRTOS/portable/GCC/ARM_CM4F/port.o ./ThirdParty/FreeRTOS/portable/GCC/ARM_CM4F/port.su

.PHONY: clean-ThirdParty-2f-FreeRTOS-2f-portable-2f-GCC-2f-ARM_CM4F

