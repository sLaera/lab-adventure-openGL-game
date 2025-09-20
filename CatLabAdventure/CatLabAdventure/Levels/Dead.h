#pragma once
#include "../Classes/Object.h"
#include "../Objects/suzanne.h"
#include "../Objects/Player.h"
#include "../Objects/Pavimento.h"
#include "../Constants/appProperties.h"
#include "../Objects/Menu.h"

class Dead : public LevelManager {
private:
			bool openImgui;
			Menu* gameover;
			Menu* omino;
			Menu* riavvia;
			Menu* menu;
			Menu* statistiche;
			Menu* riavviascritta;
			Menu* menuscritta;
			Menu* impostazioniscritta;
			Menu* sangue;

public:
	        Dead();

			void init() override;

			void render() override;

};