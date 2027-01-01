/* Direction E drawing primitives. All state and input remain with the callers. */
TTF_Font* E_heading;
TTF_Font* E_bodyMedium;
static bool e_owns_heading;
static const E_Palette e_dark={
	.canvas={0,0,0,255}, .primary={255,255,255,255}, .secondary={201,201,201,255},
	.band={255,255,255,255}, .selected={0,0,0,255}, .selected_detail={43,43,43,255},
	.panel={36,36,36,255}, .key_border={90,90,90,255}, .level_track={108,108,108,255},
	.amber={255,179,64,255}, .red={255,89,89,255},
};
static const E_Palette e_light={
	.canvas={255,255,255,255}, .primary={0,0,0,255}, .secondary={74,74,74,255},
	.band={0,0,0,255}, .selected={255,255,255,255}, .selected_detail={201,201,201,255},
	.panel={240,240,240,255}, .key_border={110,110,110,255}, .level_track={112,112,112,255},
	.amber={153,88,0,255}, .red={184,32,49,255},
};
const E_Palette* E_palette=&e_dark;

#define E_APPEARANCE_PATH SHARED_USERDATA_PATH "/appearance.cfg"

bool E_isLight(void) {
	return E_palette==&e_light;
}

void E_loadAppearance(void) {
	E_palette=&e_dark;
	FILE* file=fopen(E_APPEARANCE_PATH,"rb");
	if (!file) return;
	char text[8];
	size_t size=fread(text,1,sizeof(text),file);
	bool valid=feof(file) && !ferror(file);
	fclose(file);
	if (!valid) return;
	if ((size==5 && !memcmp(text,"Light",5)) ||
	    (size==6 && !memcmp(text,"Light\n",6)) ||
	    (size==7 && !memcmp(text,"Light\r\n",7)))
		E_palette=&e_light;
}

bool E_saveAppearance(bool light) {
	if (light==E_isLight()) return true;
	char temporary[]=E_APPEARANCE_PATH ".XXXXXX";
	int fd=mkstemp(temporary);
	if (fd<0) return false;
	const char* value=light?"Light\n":"Dark\n";
	size_t length=strlen(value);
	bool written=write(fd,value,length)==(ssize_t)length && fsync(fd)==0;
	bool closed=close(fd)==0;
	if (!written || !closed || rename(temporary,E_APPEARANCE_PATH)!=0) {
		unlink(temporary);
		return false;
	}
	E_palette=light?&e_light:&e_dark;
	return true;
}

void E_clear(SDL_Surface* screen) {
	if (E_isLight())
		SDL_FillRect(screen,NULL,SDL_MapRGB(screen->format,E_palette->canvas.r,E_palette->canvas.g,E_palette->canvas.b));
	else GFX_clear(screen);
}

void E_configurePauseOverlay(SDL_Surface* overlay) {
	// Keep Dark's original 0xd8 blend. The approved 85% Light rounds to 217/255.
	SDL_SetSurfaceBlendMode(overlay,SDL_BLENDMODE_BLEND);
	SDL_SetSurfaceAlphaMod(overlay,E_isLight()?217:0xd8);
	SDL_FillRect(overlay,NULL,SDL_MapRGB(overlay->format,
		E_palette->canvas.r,E_palette->canvas.g,E_palette->canvas.b));
}

static TTF_Font* E_openFont(const char* path,int size) {
	TTF_Font* face=TTF_OpenFont(path,SCALE1(size));
	return face ? face : TTF_OpenFont(FONT_PATH,SCALE1(size));
}

void E_fill(SDL_Surface* dst, SDL_Rect rect, SDL_Color color) {
	if (rect.w>0 && rect.h>0)
		SDL_FillRect(dst,&rect,SDL_MapRGB(dst->format,color.r,color.g,color.b));
}

static void E_box(SDL_Surface* dst,SDL_Rect rect,SDL_Color color) {
	int corner=SCALE1(1);
	E_fill(dst,(SDL_Rect){rect.x+corner,rect.y,rect.w-2*corner,rect.h},color);
	E_fill(dst,(SDL_Rect){rect.x,rect.y+corner,rect.w,rect.h-2*corner},color);
}

void E_select(SDL_Surface* dst,int x,int center,int width,int height) {
	E_box(dst,(SDL_Rect){x,center-height/2,width,height},E_palette->band);
}

int E_text(SDL_Surface* dst,TTF_Font* face,const char* label,SDL_Color color,int x,int center,int width,int align) {
	if (!label || !*label || width<=0) return 0;
	char display[512];
	size_t length=strlen(label);
	size_t end=MIN(length,sizeof(display)-4);
	while (end && (((unsigned char)label[end]&0xc0)==0x80)) end--;
	memcpy(display,label,end);
	display[end]=0;
	int measured=0;
	TTF_SizeUTF8(face,display,&measured,NULL);
	if (end<length || measured>width) {
		for (;;) {
			memcpy(display+end,"...",4);
			TTF_SizeUTF8(face,display,&measured,NULL);
			if (measured<=width) break;
			if (!end) return 0;
			do { end--; } while (end && (((unsigned char)display[end]&0xc0)==0x80));
		}
	}
	SDL_Surface* text=TTF_RenderUTF8_Blended(face,display,color);
	if (!text) return 0;
	int rendered=MIN(text->w,width);
	int offset=align==1 ? width-rendered : align==2 ? (width-rendered)/2 : 0;
	SDL_BlitSurface(text,&(SDL_Rect){0,0,rendered,text->h},dst,
		&(SDL_Rect){x+offset,center-text->h/2});
	SDL_FreeSurface(text);
	return rendered;
}

void E_circle(SDL_Surface* dst,int x,int y,int radius,bool filled,SDL_Color color) {
	int inner=radius-SCALE1(1);
	for (int dy=-radius;dy<=radius;dy++) {
		for (int dx=-radius;dx<=radius;dx++) {
			int distance=dx*dx+dy*dy;
			if (distance<=radius*radius && (filled || distance>=inner*inner))
				E_fill(dst,(SDL_Rect){x+dx,y+dy,1,1},color);
		}
	}
}

void E_scroll(SDL_Surface* dst,int first_center,int pitch,int row_height,int start,int shown,int total) {
	if (shown<=0 || shown>=total || pitch<=0 || row_height<=0) return;
	int x=dst->w-SCALE1(PADDING)+SCALE1(4);
	int y=first_center-row_height/2;
	int height=(shown-1)*pitch+row_height;
	int last=total-shown;
	start=MAX(0,start);
	start=MIN(start,last);
	int thumb=MAX(SCALE1(6),(int)((long long)height*shown/total));
	thumb=MIN(thumb,height);
	int offset=(int)((long long)(height-thumb)*start/last);
	E_fill(dst,(SDL_Rect){x,y,SCALE1(1),height},E_palette->panel);
	E_fill(dst,(SDL_Rect){x,y+offset,SCALE1(1)+1,thumb},E_palette->secondary);
}

void E_wrap(SDL_Surface* dst,TTF_Font* face,const char* text,SDL_Rect area,bool center) {
	if (!text || !*text || area.w<=0 || area.h<=0) return;
	E_Lines lines=E_wrapLines(face,text,area.w);
	int pitch=TTF_FontLineSkip(face);
	if (lines.count*pitch>area.h && face!=font.tiny) {
		E_freeLines(lines);
		face=font.tiny;
		lines=E_wrapLines(face,text,area.w);
		pitch=TTF_FontLineSkip(face);
	}
	int visible=MIN(lines.count,area.h/pitch);
	int y=area.y+(center?(area.h-visible*pitch)/2:0)+pitch/2;
	for (int i=0;i<visible;i++)
		E_text(dst,face,lines.items[i],E_palette->primary,area.x,y+i*pitch,area.w,center?2:0);
	E_freeLines(lines);
}

enum E_BatteryColor { E_BATTERY_WHITE, E_BATTERY_AMBER, E_BATTERY_RED };

static enum E_BatteryColor E_batteryColor(int percent) {
	if (percent<=15) return E_BATTERY_RED;
	if (percent<=30) return E_BATTERY_AMBER;
	return E_BATTERY_WHITE;
}

static int E_batteryFill(int percent) {
	return (SCALE1(19)*percent+50)/100;
}

static bool E_batteryChanged(unsigned int before, unsigned int after) {
	if (before==after) return false;
	if (PWR_charging(before)!=PWR_charging(after)) return true;
	if (PWR_charging(after)) return false;
	int old_percent=PWR_charge(before), percent=PWR_charge(after);
	return E_batteryColor(old_percent)!=E_batteryColor(percent) ||
	       E_batteryFill(old_percent)!=E_batteryFill(percent);
}

static void E_battery(SDL_Surface* dst,int x,int center) {
	unsigned int sample=PWR_batterySnapshot();
	int percent=PWR_charge(sample);
	bool charging=PWR_charging(sample);
	enum E_BatteryColor state=charging?E_BATTERY_WHITE:E_batteryColor(percent);
	SDL_Color color=state==E_BATTERY_RED?E_palette->red:
	                state==E_BATTERY_AMBER?E_palette->amber:E_palette->primary;
	int w=SCALE1(25),h=SCALE1(12)+1,border=SCALE1(1)+1;
	int y=center-h/2;
	E_fill(dst,(SDL_Rect){x,y,w,border},color);
	E_fill(dst,(SDL_Rect){x,y+h-border,w,border},color);
	E_fill(dst,(SDL_Rect){x,y,border,h},color);
	E_fill(dst,(SDL_Rect){x+w-border,y,border,h},color);
	E_fill(dst,(SDL_Rect){x+w+SCALE1(1),center-SCALE1(2),SCALE1(2),SCALE1(4)},color);
	if (charging)
		E_text(dst,font.medium,"+",color,x+border,center,w-2*border,2);
	else
		E_fill(dst,(SDL_Rect){x+SCALE1(3),y+SCALE1(3),E_batteryFill(percent),h-SCALE1(6)},color);
}

static void E_glyph(int asset,SDL_Surface* dst,SDL_Rect rect) {
	if (E_isLight()) SDL_SetSurfaceColorMod(gfx.assets,0,0,0);
	GFX_blitAsset(asset,NULL,dst,&rect);
	if (E_isLight()) SDL_SetSurfaceColorMod(gfx.assets,255,255,255);
}

void E_drawSetting(SDL_Surface* dst,int x,int y,int setting,int value) {
	bool brightness=setting==1;
	int min=brightness?BRIGHTNESS_MIN:VOLUME_MIN;
	int max=brightness?BRIGHTNESS_MAX:VOLUME_MAX;
	E_box(dst,(SDL_Rect){x,y-SCALE1(12),E_SETTING_WIDTH,E_SETTING_HEIGHT},E_palette->panel);
	int asset=brightness?ASSET_BRIGHTNESS:value>min?ASSET_VOLUME:ASSET_VOLUME_MUTE;
	E_glyph(asset,dst,(SDL_Rect){x+SCALE1(5),y-asset_rects[asset].h/2});
	E_text(dst,font.small,brightness?"Brightness":"Volume",E_palette->primary,x+SCALE1(26),y,SCALE1(65),0);
	if (!brightness && value<=min)
		E_text(dst,font.small,"Muted",E_palette->secondary,x+SCALE1(89),y,SCALE1(46),1);
	else {
		int bar=SCALE1(42),xbar=x+E_SETTING_WIDTH-bar-SCALE1(8);
		int level=MIN(bar,MAX(0,bar*(value-min)/(max-min)));
		E_fill(dst,(SDL_Rect){xbar,y-2,bar,5},E_palette->level_track);
		E_fill(dst,(SDL_Rect){xbar,y-3,level,7},E_palette->primary);
	}
}

static int E_hardware(SDL_Surface* dst,int setting) {
	int right=dst->w-SCALE1(PADDING), y=SCALE1(21);
	if (setting && !GetHDMI()) {
		E_drawSetting(dst,right-E_SETTING_WIDTH,y,setting,setting==1?GetBrightness():GetVolume());
		return E_SETTING_WIDTH+SCALE1(2);
	}
	E_battery(dst,right-SCALE1(28),y);
	int width=SCALE1(31);
	if (PLAT_isOnline()) {
		E_glyph(ASSET_WIFI,dst,(SDL_Rect){right-width-SCALE1(18),y-SCALE1(5)});
		width+=SCALE1(21);
	}
	return width;
}

static int E_keycap(SDL_Surface* dst,const char* key,int x,int center) {
	int width=0;
	TTF_SizeUTF8(font.medium,key,&width,NULL);
	width=MAX(SCALE1(18),width+SCALE1(8));
	E_box(dst,(SDL_Rect){x,center-SCALE1(9),width,SCALE1(18)},E_palette->key_border);
	E_box(dst,(SDL_Rect){x+SCALE1(1),center-SCALE1(8),width-SCALE1(2),SCALE1(16)},E_palette->panel);
	E_text(dst,font.medium,key,E_palette->primary,x,center,width,2);
	return width;
}

static int E_prompts(char** pairs,int primary,SDL_Surface* dst,int align_right) {
	int widths[6]={0}, total=0;
	char labels[6][40]={{0}};
	int count=0;
	for (;count<6 && pairs[2*count];count++) {
		int i=count;
		if (HAS_SKINNY_SCREEN && i!=primary) continue;
		const char* key=pairs[2*i];
		snprintf(labels[i],sizeof(labels[i]),"%s",pairs[2*i+1]);
		bool uppercase=true;
		for (size_t j=0;labels[i][j];j++) if (islower((unsigned char)labels[i][j])) uppercase=false;
		if (uppercase)
			for (size_t j=1;labels[i][j];j++) labels[i][j]=tolower((unsigned char)labels[i][j]);
		int kw=0,aw=0;
		TTF_SizeUTF8(font.medium,key,&kw,NULL);
		TTF_SizeUTF8(font.small,labels[i],&aw,NULL);
		widths[i]=(MAX(SCALE1(18),kw+SCALE1(8)))+SCALE1(4)+aw;
		total+=widths[i]+(total?SCALE1(9):0);
	}
	int margin=SCALE1(PADDING);
	int first=0;
	while (total>dst->w-2*margin && first<count-1) {
		if (widths[first]) total-=widths[first]+SCALE1(9);
		first++;
	}
	int x=align_right?dst->w-margin-total:margin;
	int center=dst->h-SCALE1(16);
	for (int i=first;i<count;i++) if (widths[i]) {
		int width=E_keycap(dst,pairs[2*i],x,center)+SCALE1(4);
		E_text(dst,font.small,labels[i],E_palette->primary,x+width,center,widths[i]-width+2,0);
		x+=widths[i]+SCALE1(9);
	}
	return total;
}

/* Preserve explicit line breaks and split long words only when they cannot fit. */
E_Lines E_wrapLines(TTF_Font* face,const char* text,int width) {
	E_Lines lines={0};
	if (!text || !*text || width<=0) return lines;
	while (*text) {
		char line[512]={0};
		const char* next=text;
		size_t size=0, word=0;
		int pixels=0;
		while (*next && *next!='\n') {
			const char* end=next+1;
			while (((unsigned char)*end&0xc0)==0x80) end++;
			size_t bytes=end-next;
			if (size+bytes>=sizeof(line)) break;
			memcpy(line+size,next,bytes);
			line[size+bytes]=0;
			TTF_SizeUTF8(face,line,&pixels,NULL);
			if (size && pixels>width) {
				if (word && *next!=' ') size=word;
				next=text+size;
				break;
			}
			if (*next==' ') word=size;
			size+=bytes;
			next=end;
		}
		const char* advance=next;
		while (*advance==' ') advance++;
		if (*advance=='\n') advance++;
		while (size && (line[size-1]==' ' || line[size-1]=='\r')) size--;
		line[size]=0;
		char** resized=realloc(lines.items,(lines.count+1)*sizeof(*lines.items));
		if (!resized) break;
		lines.items=resized;
		char* copy=strdup(line);
		if (!copy) break;
		lines.items[lines.count++]=copy;
		text=advance;
	}
	return lines;
}

void E_freeLines(E_Lines lines) {
	for (int i=0;i<lines.count;i++) free(lines.items[i]);
	free(lines.items);
}
