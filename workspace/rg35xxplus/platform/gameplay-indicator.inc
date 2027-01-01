/* The state belongs to the presentation thread. No core pixels are modified. */
typedef struct {
	bool sampled;
	uint32_t sampled_at, changed_at;
	int brightness, volume, muted;
	int kind, value;
} GameplayIndicator;

static GameplayIndicator indicator;
static SDL_atomic_t pending_adjustment;

void PLAT_noteGameplayAdjustment(int brightness) {
	SDL_AtomicSet(&pending_adjustment,brightness?1:2);
}

static void sampleGameplayIndicator(GameplayIndicator* state,uint32_t now,int brightness,int volume,int muted) {
	if (state->sampled) {
		if (brightness!=state->brightness) {
			state->kind=1;
			state->value=brightness;
			state->changed_at=now;
		}
		else if (volume!=state->volume || muted!=state->muted) {
			state->kind=2;
			state->value=muted?0:volume;
			state->changed_at=now;
		}
	}
	state->sampled=true;
	state->sampled_at=now;
	state->brightness=brightness;
	state->volume=volume;
	state->muted=muted;
}

static void expireGameplayIndicator(GameplayIndicator* state,uint32_t now) {
	if (state->kind && now-state->changed_at>=2000) state->kind=0;
}

static bool updateGameplayIndicator(uint32_t now) {
	int kind=indicator.kind,value=indicator.value;
	int requested=SDL_AtomicGet(&pending_adjustment)?SDL_AtomicSet(&pending_adjustment,0):0;
	if (!indicator.sampled || now-indicator.sampled_at>=40)
		sampleGameplayIndicator(&indicator,now,GetBrightness(),GetVolume(),GetMute());
	if (requested) {
		indicator.kind=requested;
		indicator.value=requested==1?indicator.brightness:indicator.muted?0:indicator.volume;
		indicator.changed_at=now;
	}
	expireGameplayIndicator(&indicator,now);
	return kind!=indicator.kind || value!=indicator.value;
}

#define SETTING_VOLUME_LEVELS (VOLUME_MAX-VOLUME_MIN+1)
#define SETTING_LEVELS (SETTING_VOLUME_LEVELS+BRIGHTNESS_MAX-BRIGHTNESS_MIN+1)
#define SETTING_COLUMN_ROWS ((SETTING_LEVELS+1)/2)

static SDL_Rect settingTile(int index) {
	// A transparent gutter protects neighbouring tiles when the output scales.
	return (SDL_Rect){
		(index/SETTING_COLUMN_ROWS)*(E_SETTING_WIDTH+2)+1,
		(index%SETTING_COLUMN_ROWS)*(E_SETTING_HEIGHT+2)+1,
		E_SETTING_WIDTH,E_SETTING_HEIGHT,
	};
}

void PLAT_prepareGameplayIndicator(void) {
	if (vid.setting_texture) return;
	SDL_Surface* atlas=SDL_CreateRGBSurface(0,2*(E_SETTING_WIDTH+2),
		SETTING_COLUMN_ROWS*(E_SETTING_HEIGHT+2),32,RGBA_MASK_8888);
	if (atlas) {
		SDL_FillRect(atlas,NULL,0);
		for (int index=0;index<SETTING_LEVELS;index++) {
			bool volume=index<SETTING_VOLUME_LEVELS;
			int value=volume?VOLUME_MIN+index:BRIGHTNESS_MIN+index-SETTING_VOLUME_LEVELS;
			SDL_Rect tile=settingTile(index);
			E_drawSetting(atlas,tile.x,tile.y+SCALE1(12),volume?2:1,value);
		}
		vid.setting_texture=SDL_CreateTextureFromSurface(vid.renderer,atlas);
		SDL_FreeSurface(atlas);
	}
	if (!vid.setting_texture) LOG_error("Gameplay indicator cache unavailable: %s\n",SDL_GetError());
}

static void drawGameplayIndicator(void) {
	if (!indicator.kind || !vid.setting_texture) return;
	bool volume=indicator.kind==2;
	int min=volume?VOLUME_MIN:BRIGHTNESS_MIN;
	int max=volume?VOLUME_MAX:BRIGHTNESS_MAX;
	int value=MAX(min,MIN(max,indicator.value));
	int index=(volume?0:SETTING_VOLUME_LEVELS)+value-min;
	SDL_Rect tile=settingTile(index);
	SDL_Rect rect={device_width-SCALE1(PADDING)-E_SETTING_WIDTH,SCALE1(9),E_SETTING_WIDTH,E_SETTING_HEIGHT};
	if (rotate && !on_hdmi) {
		int x=rect.x, y=rect.y;
		rect.x=y;
		rect.y=device_width-x;
		SDL_RenderCopyEx(vid.renderer,vid.setting_texture,&tile,&rect,rotate*90,&(SDL_Point){0,0},SDL_FLIP_NONE);
	}
	else SDL_RenderCopy(vid.renderer,vid.setting_texture,&tile,&rect);
}
