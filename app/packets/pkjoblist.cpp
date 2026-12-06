// Earth & Beyond client (reconstruction): app\packets\pkjoblist.cpp. Notes at the end of the file.
#include "pkjoblist.h"
#include "..\shared\g_assert.h"
#include "nstrdup.h"
#include <string.h>
#include <stdio.h>


JobListPacketClass::JobListPacketClass() :
	JobCount(0)
{
}

JobListPacketClass::JobListPacketClass(PacketClass *raw)
{
	raw->Get_Data(&JobCount, sizeof(JobCount));
	JobList.resize(JobCount);
	for (int i = 0; i < JobCount; i++) {
		JobStruct *job = new JobStruct;
		raw->Get_Data(&job->Unknown00, sizeof(job->Unknown00));
		raw->Get_Data(&job->Unknown04, sizeof(job->Unknown04));
		raw->Get_Data(&job->Unknown08, sizeof(job->Unknown08));
		raw->Get_Data(&job->Unknown0C, sizeof(job->Unknown0C));
		char *string = raw->Get_String();
		job->Title = string;
		delete [] string;
		string = raw->Get_String();
		job->Unknown20 = string;
		delete [] string;
		string = raw->Get_String();
		job->Unknown30 = string;
		delete [] string;
		JobList[i] = job;
	}
}

JobListPacketClass::~JobListPacketClass()
{
	for (std::vector<JobStruct *>::iterator it = JobList.begin(); it != JobList.end(); ++it) {
		delete *it;
	}
	JobList.clear();
}

PacketClass *JobListPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(147, Get_Data_Size());
	raw->Add_Data(&JobCount, sizeof(JobCount));
	for (int i = 0; i < JobCount; i++) {
		JobStruct *job = JobList[i];


















		FAIL_IF(!job) {
			delete raw;
			return(NULL);
		}
		raw->Add_Data(&job->Unknown00, sizeof(job->Unknown00));
		raw->Add_Data(&job->Unknown04, sizeof(job->Unknown04));
		raw->Add_Data(&job->Unknown08, sizeof(job->Unknown08));
		raw->Add_Data(&job->Unknown0C, sizeof(job->Unknown0C));
		raw->Add_String(job->Title.c_str());
		raw->Add_String(job->Unknown20.c_str());
		raw->Add_String(job->Unknown30.c_str());
	}
	return(raw);
}

int JobListPacketClass::Get_Data_Size()
{
	int size = sizeof(JobCount);
	for (int i = 0; i < JobCount; i++) {
		JobStruct *job = JobList[i];
		FAIL_IF(!job) {
			return(0);
		}
		size += sizeof(job->Unknown00) + sizeof(job->Unknown04) + sizeof(job->Unknown08) + sizeof(job->Unknown0C) + job->Title.length() + 1 + job->Unknown20.length() + 1 + job->Unknown30.length() + 1;
	}
	return(size);
}

int JobListPacketClass::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	return(_snprintf(buffer, len, "%s", "JobList"));
}

void JobListPacketClass::Add(int job_id, int category, const char *title, int level, const char *sponsor, int unknown08, const char *reward)
{
	JobStruct *job = new JobStruct;
	job->Unknown00 = job_id;
	job->Unknown04 = category;
	job->Unknown08 = unknown08;
	job->Unknown0C = level;
	job->Title = title;
	job->Unknown20 = sponsor;
	job->Unknown30 = reward;
	JobList.push_back(job);
	JobCount++;
}


JobDescriptionPacketClass::JobDescriptionPacketClass(unsigned int job_id, bool still_avail, const char *title, const char *description) :
	JobID(job_id),
	StillAvail(still_avail),
	Title(NULL),
	Description(NULL)
{
	Title = nstrdup(title);
	Description = nstrdup(description);
}

JobDescriptionPacketClass::JobDescriptionPacketClass(PacketClass *raw) :
	JobID(0),
	StillAvail(false),
	Title(NULL),
	Description(NULL)
{
	raw->Get_Data(&JobID, sizeof(JobID));
	raw->Get_Data(&StillAvail, sizeof(StillAvail));
	Title = raw->Get_String();
	Description = raw->Get_String();
}

JobDescriptionPacketClass::~JobDescriptionPacketClass()
{
	delete [] Title;
	Title = NULL;
	delete [] Description;
	Description = NULL;
}

PacketClass *JobDescriptionPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(148, Get_Data_Size());
	raw->Add_Data(&JobID, sizeof(JobID));
	raw->Add_Data(&StillAvail, sizeof(StillAvail));
	raw->Add_String(Title);
	raw->Add_String(Description);
	return(raw);
}



















int JobDescriptionPacketClass::Get_Data_Size()
{
	FAIL_IF(!Title || !Description) {
		return(0);
	}
	return(strlen(Description) + strlen(Title) + 2 + sizeof(JobID) + sizeof(StillAvail));
}

int JobDescriptionPacketClass::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	return(_snprintf(buffer, len, "%s {JobID: %u StillAvail: %s Title: %s Description: %s}", "JobDescription", JobID, StillAvail ? "yes" : "no", Title, Description));
}

JobDeletePacketClass::JobDeletePacketClass(unsigned int job_id) : JobID(job_id)  // NAME 5 thunk probable [job_id 2]
{
}

JobDeletePacketClass::JobDeletePacketClass(PacketClass *raw) : JobID(0)
{
	raw->Get_Data(&JobID, sizeof(JobID));
}

PacketClass *JobDeletePacketClass::Encode()
{
	PacketClass *raw = new PacketClass(149, Get_Data_Size());
	raw->Add_Data(&JobID, sizeof(JobID));
	return(raw);
}

int JobDeletePacketClass::Get_Data_Size()
{
	return(sizeof(JobID));
}

int JobDeletePacketClass::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	return(_snprintf(buffer, len, "%s {JobID: %u}", "JobDelete", JobID));
}

JobAcceptReplyPacketClass::JobAcceptReplyPacketClass(int job_id, int accept_status, int seconds_remaining) : JobID(job_id), AcceptStatus(accept_status), SecondsRemaining(seconds_remaining)
{
}

JobAcceptReplyPacketClass::JobAcceptReplyPacketClass(PacketClass *raw)
{
	raw->Get_Data(&JobID, sizeof(JobID));
	raw->Get_Data(&AcceptStatus, sizeof(AcceptStatus));
	raw->Get_Data(&SecondsRemaining, sizeof(SecondsRemaining));
}

PacketClass *JobAcceptReplyPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(150, Get_Data_Size());
	raw->Add_Data(&JobID, sizeof(JobID));
	raw->Add_Data(&AcceptStatus, sizeof(AcceptStatus));
	raw->Add_Data(&SecondsRemaining, sizeof(SecondsRemaining));
	return(raw);
}

int JobAcceptReplyPacketClass::Get_Data_Size()
{
	return(sizeof(JobID) + sizeof(AcceptStatus) + sizeof(SecondsRemaining));
}

int JobAcceptReplyPacketClass::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	return(_snprintf(buffer, len, "%s {JobID: %u AcceptStatus: %d SecondsRemaining: %u}", "JobAcceptReply", JobID, AcceptStatus, SecondsRemaining));
}


/*
**	Reconstruction notes (pkjoblist.cpp)
**
**	* Client 0x895F00-0x897490 (the object ends with the guarded static every <string> includer has,
**	  0xC416FC, atexit 0x42B320). Drafted from the client by the packet decoder (tools/re/pkdecode.py,
**	  pkemit.py): members from the raw message's Get / Build's Add (sizes) and Print (types,
**	  names: 'Name=%d'), the constructors' stores in the initialiser list.
**	* Opcode 148 written by hand (builder P4, 2026-10-27); its Get_Data_Size's FAIL_IF is on the client's
**	  line 177 (blank lines above it).
**	* Opcode 147 written by hand (builder P5, 2026-10-27), 8 of 8 exact: JobStruct's third string is
**	  constructed out of line in the raw constructor (0x603BB0) and inline in Add, by budget alone. The
**	  vector<JobStruct *> insert 0x8971A0 and erase 0x897440 at the end of the object are pointer
**	  instances: the same bytes as every other (D54's ambiguous column).
*/
