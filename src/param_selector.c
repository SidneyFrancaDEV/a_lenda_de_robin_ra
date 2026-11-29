#include "../include/param_selector.h"
#include <stdbool.h>

void param_operation(FunctionParams* param, Button button){

		if (param->state && button.operation == ADDITION) {
			if (param->value < param->max_value) {
				param->value += 1.0f;
			}
		}

		if (param->state && button.operation == SUBTRACTION) {
			if (param->value >= param->min_value) {
				param->value -= 1.0f;
			}
		}
}