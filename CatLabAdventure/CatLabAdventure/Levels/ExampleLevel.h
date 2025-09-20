#pragma once
#include "../Classes/Object.h"
#include "../Objects/suzanne.h"

class ExampleLevel : public LevelManager {
private:
			Suzanne* suzanne;
			Suzanne* suzanne2;

public:
			ExampleLevel();

			void init() override;

			void render() override;

			void finish();

			void restart();

};