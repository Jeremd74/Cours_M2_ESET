################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
S_SRCS += \
../Startup/startup_stm32f446retx.s 

OBJS += \
./Startup/startup_stm32f446retx.o 

S_DEPS += \
./Startup/startup_stm32f446retx.d 


# Each subdirectory must supply rules for building sources it contributes
Startup/%.o: ../Startup/%.s Startup/subdir.mk
	arm-none-eabi-gcc -mcpu=cortex-m4 -g3 -DDEBUG -c -I"C:/Users/Jerem/Documents/GitHub/Cours_M2_ESET/ETRS903_RTOS/STM32F446_FreeRTOS_Template/Drivers" -I"C:/Users/Jerem/Documents/GitHub/Cours_M2_ESET/ETRS903_RTOS/STM32F446_FreeRTOS_Template/Inc" -I"C:/Users/Jerem/Documents/GitHub/Cours_M2_ESET/ETRS903_RTOS/STM32F446_FreeRTOS_Template/Src" -I"C:/Users/Jerem/Documents/GitHub/Cours_M2_ESET/ETRS903_RTOS/STM32F446_FreeRTOS_Template/Drivers/CMSIS/Device/ST/STM32F4xx" -I"C:/Users/Jerem/Documents/GitHub/Cours_M2_ESET/ETRS903_RTOS/STM32F446_FreeRTOS_Template/Drivers/CMSIS/Device/ST/STM32F4xx/Include" -I"C:/Users/Jerem/Documents/GitHub/Cours_M2_ESET/ETRS903_RTOS/STM32F446_FreeRTOS_Template/Drivers/CMSIS/Include" -I"C:/Users/Jerem/Documents/GitHub/Cours_M2_ESET/ETRS903_RTOS/STM32F446_FreeRTOS_Template/ThirdParty" -I"C:/Users/Jerem/Documents/GitHub/Cours_M2_ESET/ETRS903_RTOS/STM32F446_FreeRTOS_Template/ThirdParty/FreeRTOS" -I"C:/Users/Jerem/Documents/GitHub/Cours_M2_ESET/ETRS903_RTOS/STM32F446_FreeRTOS_Template/ThirdParty/FreeRTOS/portable/GCC/ARM_CM4F" -I"C:/Users/Jerem/Documents/GitHub/Cours_M2_ESET/ETRS903_RTOS/STM32F446_FreeRTOS_Template/ThirdParty/FreeRTOS/include" -I"C:/Users/Jerem/Documents/GitHub/Cours_M2_ESET/ETRS903_RTOS/STM32F446_FreeRTOS_Template/ThirdParty/tracealyzer/Inc" -x assembler-with-cpp -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@" "$<"

clean: clean-Startup

clean-Startup:
	-$(RM) ./Startup/startup_stm32f446retx.d ./Startup/startup_stm32f446retx.o

.PHONY: clean-Startup

