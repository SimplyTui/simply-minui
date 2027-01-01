#include "build-metadata.h"

typedef struct {
	char os[80];
	char device[128];
} SystemIdentity;

static bool parseBaseOSVersion(const char* source,char version[32]) {
	if (!source) return false;
	size_t size=strcspn(source,"\r\n");
	if (size>=32) return false;
	if (size>=2 && (*source=='"' || *source=='\x27') && source[size-1]==*source) {
		source++;
		size-=2;
	}
	size_t first=size && *source=='v'?1:0;
	if (first==size || !isdigit((unsigned char)source[first])) return false;
	for (size_t i=0;i<size;i++)
		if (!isalnum((unsigned char)source[i]) && !strchr(".+-_",source[i])) return false;
	memcpy(version,source,size);
	version[size]=0;
	return true;
}

static void readBaseOSVersion(const char* environment,const char* path,char version[32]) {
	strcpy(version,"Unavailable");
	FILE* file=fopen(path,"r");
	if (file) {
		char line[128];
		bool found=false;
		while (fgets(line,sizeof(line),file)) {
			static const char prefix[]="BASEOS_VERSION=";
			if (strncmp(line,prefix,sizeof(prefix)-1)==0 &&
			    parseBaseOSVersion(line+sizeof(prefix)-1,version)) {
				found=true;
				break;
			}
		}
		fclose(file);
		if (found) return;
	}
	parseBaseOSVersion(environment,version);
}

static SystemIdentity getSystemIdentity(void) {
	SystemIdentity identity;
	char version[32];
	readBaseOSVersion(getenv("BASEOS_VERSION"),"/etc/baseos-release",version);
	snprintf(identity.os,sizeof(identity.os),"BaseOS %s",version);
	const char* model=PLAT_getModel();
	snprintf(identity.device,sizeof(identity.device),"%s",model && *model?model:"Unavailable");
	return identity;
}

static void logBuildIdentity(const SystemIdentity* identity) {
	LOG_info("Launcher: %s\n",LAUNCHER_RELEASE);
	LOG_info("OS: %s\n",identity->os);
	LOG_info("Device: %s\n",identity->device);
	LOG_info("Upstream MinUI version: %s\n",UPSTREAM_RELEASE);
	LOG_info("Upstream MinUI commit: %s\n",UPSTREAM_COMMIT);
	LOG_info("Git commit: %s (%s)\n",LAUNCHER_SOURCE_COMMIT,LAUNCHER_SOURCE_STATE);
	LOG_info("Source SHA-256: %s\n",LAUNCHER_SOURCE_SHA256);
	LOG_info("Build date (UTC): %s\n",LAUNCHER_BUILD_DATE);
	LOG_info("Compiler version: %s\n",__VERSION__);
}
