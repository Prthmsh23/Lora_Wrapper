################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (11.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/Lora/LoraWrap.c \
../Drivers/Lora/SX1278.c \
../Drivers/Lora/SX1278_hw.c 

OBJS += \
./Drivers/Lora/LoraWrap.o \
./Drivers/Lora/SX1278.o \
./Drivers/Lora/SX1278_hw.o 

C_DEPS += \
./Drivers/Lora/LoraWrap.d \
./Drivers/Lora/SX1278.d \
./Drivers/Lora/SX1278_hw.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/Lora/%.o Drivers/Lora/%.su Drivers/Lora/%.cyclo: ../Drivers/Lora/%.c Drivers/Lora/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32H723xx -c -I../Core/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Drivers-2f-Lora

clean-Drivers-2f-Lora:
	-$(RM) ./Drivers/Lora/LoraWrap.cyclo ./Drivers/Lora/LoraWrap.d ./Drivers/Lora/LoraWrap.o ./Drivers/Lora/LoraWrap.su ./Drivers/Lora/SX1278.cyclo ./Drivers/Lora/SX1278.d ./Drivers/Lora/SX1278.o ./Drivers/Lora/SX1278.su ./Drivers/Lora/SX1278_hw.cyclo ./Drivers/Lora/SX1278_hw.d ./Drivers/Lora/SX1278_hw.o ./Drivers/Lora/SX1278_hw.su

.PHONY: clean-Drivers-2f-Lora

