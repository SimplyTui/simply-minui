/* Date & Time uses the existing Clock.pak format marker and UTC RTC convention. */
#define CLOCK_FORMAT_PATH USERDATA_PATH "/show_24hour"

typedef struct {
	struct tm fields;
	time_t sampled;
	int field;
	bool hours24;
	bool edited;
	bool available;
	const char* error;
} DateTime;

static void dateTimeRead(DateTime* editor) {
	time_t now=time(NULL);
	if (editor->available && editor->sampled==now) return;
	editor->available=localtime_r(&now,&editor->fields)!=NULL;
	editor->sampled=now;
}

static void dateTimeOpen(DateTime* editor) {
	*editor=(DateTime){.hours24=exists(CLOCK_FORMAT_PATH)};
	dateTimeRead(editor);
}

static int clockWrap(int value,int min,int max) {
	if (value<min) return max;
	if (value>max) return min;
	return value;
}

static int clockDays(int year,int month) {
	static const int days[]={31,28,31,30,31,30,31,31,30,31,30,31};
	bool leap=year%4==0 && (year%100!=0 || year%400==0);
	return days[month]+(month==1 && leap);
}

static void dateTimeAdjust(DateTime* editor,int delta) {
	if (!editor->available) return;
	struct tm* t=&editor->fields;
	editor->edited=true;
	editor->error=NULL;
	switch (editor->field) {
		case 0: {
			int last_year=sizeof(time_t)==4?137:200; // Last complete selectable year.
			t->tm_year=MIN(last_year,MAX(70,t->tm_year+delta));
			break;
		}
		case 1: t->tm_mon=clockWrap(t->tm_mon+delta,0,11); break;
		case 2: t->tm_mday=clockWrap(t->tm_mday+delta,1,clockDays(t->tm_year+1900,t->tm_mon)); break;
		case 3: {
			if (editor->hours24) t->tm_hour=clockWrap(t->tm_hour+delta,0,23);
			else t->tm_hour=t->tm_hour/12*12+clockWrap(t->tm_hour%12+delta,0,11);
			break;
		}
		case 4: t->tm_min=clockWrap(t->tm_min+delta,0,59); break;
		case 5: t->tm_sec=clockWrap(t->tm_sec+delta,0,59); break;
		case 6: t->tm_hour=(t->tm_hour+12)%24; break;
	}
	t->tm_mday=MIN(t->tm_mday,clockDays(t->tm_year+1900,t->tm_mon));
}

static bool dateTimeSaveFormat(bool hours24) {
	if (!hours24) return unlink(CLOCK_FORMAT_PATH)==0 || errno==ENOENT;
	int fd=open(CLOCK_FORMAT_PATH,O_WRONLY|O_CREAT|O_CLOEXEC,0644);
	return fd>=0 && close(fd)==0;
}

static bool dateTimeSave(DateTime* editor) {
	if (!editor->available) return false;
	if (editor->edited) {
		struct tm t=editor->fields;
		t.tm_isdst=-1;
		errno=0;
		time_t target=mktime(&t);
		const struct tm* wanted=&editor->fields;
		if ((target==(time_t)-1 && errno) || t.tm_year!=wanted->tm_year ||
		    t.tm_mon!=wanted->tm_mon || t.tm_mday!=wanted->tm_mday ||
		    t.tm_hour!=wanted->tm_hour || t.tm_min!=wanted->tm_min ||
		    t.tm_sec!=wanted->tm_sec) {
			editor->error="This date and time cannot be set.";
			return false;
		}
		if (clock_settime(CLOCK_REALTIME,&(struct timespec){.tv_sec=target})!=0) {
			editor->error="Could not set the system clock.";
			return false;
		}
		editor->edited=false;
	}
	if (system("hwclock --utc -w")!=0) {
		editor->error="System clock is available. Could not save the hardware clock.";
		return false;
	}
	if (!dateTimeSaveFormat(editor->hours24)) {
		editor->error="Clock saved. Could not save the time format.";
		return false;
	}
	return true;
}

static bool dateTimeInput(DateTime* editor,bool menu_tapped,int* dirty) {
	if (PAD_justPressed(BTN_B) || menu_tapped) return false;
	if (!editor->edited) {
		time_t prior=editor->sampled;
		bool available=editor->available;
		dateTimeRead(editor);
		*dirty |= prior!=editor->sampled || available!=editor->available;
	}
	int fields=editor->hours24?6:7;
	if (PAD_justPressed(BTN_SELECT)) {
		editor->hours24=!editor->hours24;
		if (editor->hours24 && editor->field==6) editor->field=5;
		*dirty=1;
	}
	else if (PAD_justRepeated(BTN_LEFT) || PAD_justRepeated(BTN_RIGHT)) {
		editor->field=(editor->field+fields+(PAD_justRepeated(BTN_LEFT)?-1:1))%fields;
		*dirty=1;
	}
	else if (PAD_justRepeated(BTN_UP) || PAD_justRepeated(BTN_DOWN)) {
		dateTimeAdjust(editor,PAD_justRepeated(BTN_UP)?1:-1);
		*dirty=1;
	}
	else if (PAD_justPressed(BTN_A)) {
		if (dateTimeSave(editor)) return false;
		*dirty=1;
	}
	return true;
}

static void drawDateTime(SDL_Surface* screen,const DateTime* editor,int hardware) {
	int left=SCALE1(PADDING),width=screen->w-left*2;
	E_text(screen,E_heading,"Date & Time",E_palette->secondary,left,E_HEADING_Y,width-hardware,0);
	if (editor->available) {
		const struct tm* t=&editor->fields;
		const char* suffix=editor->hours24?"":t->tm_hour<12?" AM":" PM";
		int hour=editor->hours24?t->tm_hour:(t->tm_hour+11)%12+1;
		char text[48];
		snprintf(text,sizeof(text),"%04d/%02d/%02d   %02d:%02d:%02d%s",
		         t->tm_year+1900,t->tm_mon+1,t->tm_mday,hour,t->tm_min,t->tm_sec,suffix);
		const int offsets[]={0,5,8,13,16,19,22};
		char prefix[24],field[5];
		int offset=offsets[editor->field],length=editor->field==0?4:2;
		memcpy(prefix,text,offset);
		prefix[offset]=0;
		memcpy(field,text+offset,length);
		field[length]=0;
		int full=0,before=0,span=0;
		TTF_SizeUTF8(E_heading,text,&full,NULL);
		if (offset) TTF_SizeUTF8(E_heading,prefix,&before,NULL);
		TTF_SizeUTF8(E_heading,field,&span,NULL);
		int y=screen->h/2-SCALE1(10);
		E_text(screen,E_heading,text,E_palette->primary,left,y,width,2);
		E_fill(screen,(SDL_Rect){left+(width-full)/2+before,y+SCALE1(11)+1,span,SCALE1(1)},E_palette->primary);
	} else {
		E_text(screen,font.small,"System clock unavailable",E_palette->secondary,left,screen->h/2,width,2);
	}
	if (editor->error)
		E_wrap(screen,font.small,editor->error,(SDL_Rect){left,screen->h/2+SCALE1(18),width,SCALE1(55)},true);
	E_footerWithSelect(screen,"D-pad","EDIT",editor->hours24?"12 HOUR":"24 HOUR",
	                   NULL,NULL,"BACK",editor->available?"SET":NULL);
}
