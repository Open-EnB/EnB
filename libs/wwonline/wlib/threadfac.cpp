/*
**	Command & Conquer Generals Zero Hour(tm)
**	Copyright 2025 Electronic Arts Inc.
**	Modified for the Earth & Beyond client reconstruction: each change is recorded at the end of this file.
**	This program is free software: you can redistribute it and/or modify
**	it under the terms of the GNU General Public License as published by
**	the Free Software Foundation, either version 3 of the License, or
**	(at your option) any later version.
**
**	This program is distributed in the hope that it will be useful,
**	but WITHOUT ANY WARRANTY; without even the implied warranty of
**	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
**	GNU General Public License for more details.
**
**	You should have received a copy of the GNU General Public License
**	along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#define THREADFAC_CODE

#include "threadfac.h"
#ifdef _WIN32
#include <windows.h>
#endif

// MDC: Made all this dependent on _REENTRANT being defined so VC++ doesn't complain on
// single-threaded programs...


//
// Note: I chose the following type signature for thread functions
//   void function(void *data);
//
//
// Since Win32 & POSIX have different type signatures for the thread entry points
//  an intermediate system-dependent function in this file gets called first.
//  That function then calls the system independent version.  So the system dependent
//  version needs 2 Items  1) The address of the _real_ thread func 2) the data
//  to pass.  We only have 1 argument available, so you figure out the rest...
//
// This is for internal use only
//
struct ThreadInformation
{
  void     *startPoint;    // The address of the _real_ thread function, or class
  void     *data;          // data to pass to real thread function or class
  bit8      destroy;       // only applies to classes, should delete after execution?
};



//
// Start a thread inside a class
//
bit8 ThreadFactory::startThread(Runnable &runable, void *data, bit8 destroy)
{
  {
	  runable.CritSec_.lock();
	  runable.ThreadCount_++;
	  runable.CritSec_.unlock();
  }


  ThreadInformation *tInfo=new ThreadInformation;
  tInfo->startPoint=(void *)&runable;
  tInfo->data=data;
  tInfo->destroy=destroy;

  #ifdef _WIN32
    // Under windows call _beginthread (E&B's revision, 0x8B52D0)
    unsigned long handle;
    handle=_beginthread(threadClassLauncher, 0, tInfo);
    if (handle!=NULL)
      return(TRUE);
    else
    {
      {
        runable.CritSec_.lock();
        runable.ThreadCount_--;   // Ok, so it didn't really start
        runable.CritSec_.unlock();
      }
      return(FALSE);
    }
  #else // UNIX
    // Setup thread attributes for client threads
    int retval;
    pthread_attr_t threadAttr;
    pthread_attr_init(&threadAttr);
    pthread_attr_setdetachstate(&threadAttr, PTHREAD_CREATE_DETACHED);
    pthread_attr_setscope(&threadAttr,PTHREAD_SCOPE_SYSTEM);
    retval=pthread_create(NULL,&threadAttr, threadClassLauncher, tInfo);
    if (retval==0)
      return(TRUE);
    else
    {
      {
        runable.CritSec_.lock();
        runable.ThreadCount_--;   // Ok, so it didn't really start
        runable.CritSec_.unlock();
      }
      return(FALSE);
    }
  #endif
}


//
// Start a thread inside a function
//
bit8 ThreadFactory::startThread(void (*start_func)(void *), void *data)
{
  ThreadInformation *tInfo=new ThreadInformation;
  tInfo->startPoint=start_func;
  tInfo->data=data;

  #ifdef _WIN32
    // Under windows call _beginthread (E&B's revision, 0x8B5360)
    unsigned long handle;
    handle=_beginthread(threadFuncLauncher, 0, tInfo);
    if (handle!=NULL)
      return(TRUE);
    return(FALSE);
  #else // UNIX
    // Setup thread attributes for client threads
    int retval;
    pthread_attr_t threadAttr;
    pthread_attr_init(&threadAttr);
    pthread_attr_setdetachstate(&threadAttr, PTHREAD_CREATE_DETACHED);
    pthread_attr_setscope(&threadAttr,PTHREAD_SCOPE_SYSTEM);
    retval=pthread_create(NULL,&threadAttr, threadFuncLauncher, tInfo);
    if (retval==0)
      return(TRUE);
    else
      return(FALSE);
  #endif
}

#ifdef _WIN32
  void __cdecl threadFuncLauncher(void *temp)
#else  // UNIX
  void *threadFuncLauncher(void *temp)
#endif
{
  ThreadInformation *tInfo=(ThreadInformation *)temp;

  void (*start_func)(void *);
  start_func=(void (*)(void *))tInfo->startPoint;

  void     *data=tInfo->data;
  delete(tInfo);

  start_func(data);
}

#ifdef _WIN32
  void __cdecl threadClassLauncher(void *temp)
#else  // UNIX
  void *threadClassLauncher(void *temp)
#endif
{
  ThreadInformation *tInfo=(ThreadInformation *)temp;

  Runnable *thrClass=(Runnable *)tInfo->startPoint;
  void     *data=tInfo->data;
  bit8      destroy=tInfo->destroy;
  delete(tInfo);

  thrClass->run(data);

  if (destroy)     // May want to free memory after thread finishes
    delete(thrClass);

  {
	  thrClass->CritSec_.lock();
	  thrClass->ThreadCount_--;
	  thrClass->CritSec_.unlock();
  }

  #ifdef _WIN32
    ExitThread(0);
  #endif
}

Runnable::Runnable()
{
  ThreadCount_ = 0;
}

Runnable::~Runnable()
{ }

// Is there a thread running in this class
bit8 Runnable::isRunning(void)
{
  // Don't need to lock a simple assignment
  int temp=ThreadCount_;
  return((temp>0)?TRUE:FALSE);
}

// How many threads are running in this class
int Runnable::getThreadCount(void)
{
  // Don't need to lock a simple assignment
  int temp=ThreadCount_;
  return(temp);
}

#undef THREADFAC_CODE

// Earth & Beyond client (reconstruction): changes to Zero Hour matchbot's wlib/threadfac.cpp (moved from
// app/client/unknown_8b5450.cpp, 0x8B52D0-0x8B5500, between streamer.cpp and wdebug.cpp)
// EnB: Line 22: #include <windows.h> for ExitThread(0).
// EnB: Lines 23-24 at the freeze: ThreadCount_ and CritSec_ removed as statics (moved to per-instance members
//       of Runnable in threadfac.h).
// EnB: Lines 57-110, 119-149 at the freeze: #ifdef _REENTRANT removed (wlib builds without _REENTRANT defined);
//       ThreadFactory::startThread uses _beginthread (0x8B52D0 / 0x8B5360), not _beginthreadex, and locks /
//       increments runable.CritSec_ / runable.ThreadCount_.
// EnB: Lines 151-197 at the freeze: threadFuncLauncher (0x8B53A0; not static: startThread 0x8B5360 pushes its thunk 0x405E9D) and threadClassLauncher (0x8B53D0) are
//       void __cdecl (returning nothing), and threadClassLauncher decrements thrClass->ThreadCount_ under
//       thrClass->CritSec_ before ExitThread(0).
// EnB: Lines 199-200 at the freeze: Runnable::Runnable (0x8B5450) initializes ThreadCount_ = 0.
