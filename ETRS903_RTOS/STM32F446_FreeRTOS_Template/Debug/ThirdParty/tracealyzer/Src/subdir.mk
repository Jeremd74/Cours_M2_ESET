################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../ThirdParty/tracealyzer/Src/trcKernelPort.c \
../ThirdParty/tracealyzer/Src/trcSnapshotRecorder.c \
../ThirdParty/tracealyzer/Src/trcStreamingRecorder.c 

OBJS += \
./ThirdParty/tracealyzer/Src/trcKernelPort.o \
./ThirdParty/tracealyzer/Src/trcSnapshotRecorder.o \
./ThirdParty/tracealyzer/Src/trcStreamingRecorder.o 

C_DEPS += \
./ThirdParty/tracealyzer/Src/trcKernelPort.d \
./ThirdParty/tracealyzer/Src/trcSnapshotRecorder.d \
./ThirdParty/tracealyzer/Src/trcStreamingRecorder.d 


# Each subdirectory must supply rules for building sources it contributes
ThirdParty/tracealyzer/Src/%.o ThirdParty/tracealyzer/Src/%.su ThirdParty/tracealyzer/Src/%.cyclo: ../ThirdParty/tracealyzer/Src/%.c ThirdParty/tracealyzer/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F4 -DSTM32F446RETx -c -I../Inc -I"C:/Users/Jerem/Documents/GitHub/Cours_M2_ESET/ETRS903_RTOS/STM32F446_FreeRTOS_Template/Drivers" -I"C:/Users/Jerem/Documents/GitHub/Cours_M2_ESET/ETRS903_RTOS/STM32F446_FreeRTOS_Template/Src" -I"C:/Users/Jerem/Documents/GitHub/Cours_M2_ESET/ETRS903_RTOS/STM32F446_FreeRTOS_Template/Drivers/CMSIS/Device/ST/STM32F4xx" -I"C:/Users/Jerem/Documents/GitHub/Cours_M2_ESET/ETRS903_RTOS/STM32F446_FreeRTOS_Template/Drivers/CMSIS/Device/ST/STM32F4xx/Include" -I"C:/Users/Jerem/Documents/GitHub/Cours_M2_ESET/ETRS903_RTOS/STM32F446_FreeRTOS_Template/Drivers/CMSIS/Include" -I"C:/Users/Jerem/Documents/GitHub/Cours_M2_ESET/ETRS903_RTOS/STM32F446_FreeRTOS_Template/ThirdParty" -I"C:/Users/Jerem/Documents/GitHub/Cours_M2_ESET/ETRS903_RTOS/STM32F446_FreeRTOS_Template/ThirdParty/FreeRTOS" -I"C:/Users/Jerem/Documents/GitHub/Cours_M2_ESET/ETRS903_RTOS/STM32F446_FreeRTOS_Template/ThirdParty/FreeRTOS/portable/GCC/ARM_CM4F" -I"C:/Users/Jerem/Documents/GitHub/Cours_M2_ESET/ETRS903_RTOS/STM32F446_FreeRTOS_Template/ThirdParty/FreeRTOS/include" -I"C:/Users/Jerem/Documents/GitHub/Cours_M2_ESET/ETRS903_RTOS/STM32F446_FreeRTOS_Template/ThirdParty/tracealyzer/Inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-ThirdParty-2f-tracealyzer-2f-Src

clean-ThirdParty-2f-tracealyzer-2f-Src:
	-$(RM) ./ThirdParty/tracealyzer/Src/trcKernelPort.cyclo ./ThirdParty/tracealyzer/Src/trcKernelPort.d ./ThirdParty/tracealyzer/Src/trcKernelPort.o ./ThirdParty/tracealyzer/Src/trcKernelPort.su ./ThirdParty/tracealyzer/Src/trcSnapshotRecorder.cyclo ./ThirdParty/tracealyzer/Src/trcSnapshotRecorder.d ./ThirdParty/tracealyzer/Src/trcSnapshotRecorder.o ./ThirdParty/tracealyzer/Src/trcSnapshotRecorder.su ./ThirdParty/tracealyzer/Src/trcStreamingRecorder.cyclo ./ThirdParty/tracealyzer/Src/trcStreamingRecorder.d ./ThirdParty/tracealyzer/Src/trcStreamingRecorder.o ./ThirdParty/tracealyzer/Src/trcStreamingRecorder.su

.PHONY: clean-ThirdParty-2f-tracealyzer-2f-Src

