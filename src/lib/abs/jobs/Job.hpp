#ifndef JobH
#define JobH
// =============================================================================
// ABS - Advanced Batch System
// -----------------------------------------------------------------------------
//    Copyright (C) 2011      Petr Kulhanek, kulhanek@chemi.muni.cz
//    Copyright (C) 2001-2008 Petr Kulhanek, kulhanek@chemi.muni.cz
//
//     This program is free software; you can redistribute it and/or modify
//     it under the terms of the GNU General Public License as published by
//     the Free Software Foundation; either version 2 of the License, or
//     (at your option) any later version.
//
//     This program is distributed in the hope that it will be useful,
//     but WITHOUT ANY WARRANTY; without even the implied warranty of
//     MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
//     GNU General Public License for more details.
//
//     You should have received a copy of the GNU General Public License along
//     with this program; if not, write to the Free Software Foundation, Inc.,
//     51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA.
// =============================================================================

#include <ABSMainHeader.hpp>
#include <XMLDocument.hpp>
#include <iostream>
#include <QueueList.hpp>
#include <AliasList.hpp>
#include <SmallTimeAndDate.hpp>
#include <boost/shared_ptr.hpp>
#include <map>
#include <set>
#include <vector>
#include <JobType.hpp>
#include <FileName.hpp>
#include <ResourceList.hpp>

//------------------------------------------------------------------------------

// regular job
#define JFB_REGULAR         (1 << 0)

// -----------------------------------------------------------------------------

class CXMLElement;

// -----------------------------------------------------------------------------

//    https://pbsworks.com/pdfs/PBSRefGuide18.2.pdf
//    page RG-371
//    B = Job arrays only: job array is begun, meaning that at least one subjob has started
//    E = Job is exiting after having run
//    F = Job is finished.  Job has completed execution, job failed during execution, or job was deleted.
//    H = Job is held. A job is put into a held state by the server or by a user or administrator.
//        A job stays in a held state until it is released by a user or administrator.
//    M = Job was moved to another server
//    Q = Job is queued, eligible to run or be routed
//    R = Job is running
//    S =  A job is put into the suspended state when a higher priority job needs the resources.
//    T = Job is in transition (being moved to a new location)
//    U = Job is suspended due to workstation becoming busy
//    W = Job is waiting for its requested execution time to be reached or job specified a stagein
//        request which failed for some reason.
//    X = Subjobs only; subjob is finished (expired.)

enum EJobStatus {
    EJS_NONE,
    EJS_PREPARED,       // prepared job
    EJS_SUBMITTED,      // Q+H+T
    EJS_BOOTING,        // R but not pinfo
    EJS_RUNNING,        // R+S+U+B
    EJS_FINISHED,       // F+E
    EJS_KILLED,         // killed
    EJS_ERROR,          // internal error
    EJS_MOVED,          // M
    EJS_INCONSISTENT    // inconsistency
};

// -----------------------------------------------------------------------------

class CJob;
typedef boost::shared_ptr<CJob>  CJobPtr;

// -----------------------------------------------------------------------------

/// Infinity job

class ABS_PACKAGE CJob : private CXMLDocument {
public:
// constructor -----------------------------------------------------------------
        CJob(void);

// i/o methods -----------------------------------------------------------------
    /// load info file
    bool LoadInfoFile(const CSmallString& filename);

    /// load info file - data from batch system are used
    bool LoadInfoFile(void);

    /// save info file
    bool SaveInfoFile(void);

    /// save info file including permissions
    bool SaveInfoFileWithPerms(void);

    /// save AMS registry including permissions
    bool SaveAMSRegistryWithPerms(void);

    /// save info file
    bool SaveInfoFile(const CFileName& name);

    /// save job key
    bool SaveJobKey(void);

// submit methods --------------------------------------------------------------
    /// 0.0 create info file header
    void CreateHeader(void);

    /// 0.0 create info file header
    void CreateHeaderFromBatchJob(const CSmallString& siteid, const CSmallString& absvers);

    /// 1.0 create basic section
    void CreateBasicSection(void);

    /// 1.1) set external options
    void SetExternalOptions(void);

    /// 1.2) set arguments
    bool SetArguments(const CSmallString& dst,const CSmallString& js,
                      const CSmallString& res);

    bool SetOutputNumber(std::ostream& sout,int i);

    /// 1.3) check for runtime files
    bool CheckRuntimeFiles(std::ostream& sout,bool ignore);

    /// detect runtime files
    static bool AreRuntimeFiles(const CFileName& dir);

    /// 1.4) job input
    ERetStatus JobInput(std::ostream& sout,bool allowallpaths,bool inputfrominfo);

    /// 2.0) decode resources
    /// decode resources
    bool DecodeResources(std::ostream& sout,bool expertmode);

    /// last job check before it is submitted to batch server
    bool LastJobCheck(std::ostream& sout);

    /// 3.0 should submit the job
    bool ShouldSubmitJob(std::ostream& sout,bool assume_yes);

    /// submit job
    bool SubmitJob(std::ostream& sout,bool siblings,bool verbose,bool nocollection);

    /// resubmit job
    ERetStatus ResubmitJob(bool verbose);

    /// write submit section
    void WriteSubmitSection(char* p_jobid);

    /// write error section
    void WriteErrorSection(char* p_error);

// execute job -----------------------------------------------------------------
    /// get job info file name from job shell environment
    bool GetJobInfoFileName(CSmallString& info_file_name);

    /// write info about job beginning
    bool WriteStart(void);

    /// write info about job terminal start
    void WriteCLITerminalReady(const CSmallString& agent);

    /// write info about job terminal start
    void WriteGUITerminalReady(const CSmallString& agent,const CSmallString& vncid);

    /// write info about job termination
    bool WriteStop(void);

// job management methods ------------------------------------------------------
    /// kill job
    bool KillJob(bool force=false);

    /// terminate job
    bool TerminateJob(void);

    /// update job status from batch system
    bool UpdateJobStatus(void);

// information methods ---------------------------------------------------------
    /// print information about job
    void PrintJobInfo(std::ostream& sout);

    /// print information about job
    void PrintJobInfoCompact(std::ostream& sout,bool includepath,bool includecomment);

    /// print information about job in the format for collection
    void PrintJobInfoForCollection(std::ostream& sout,bool includepath,bool includecomment);

    /// print information about job
    void PrintJobQStatInfo(std::ostream& sout,bool includepath,bool includecomment,bool includeorigin);

    /// print information about resource utilization
    void PrintJobQStatUtilization(std::ostream& sout);

    /// print job status using abbreviations: P, Q, R, F, IN
    void PrintJobStatus(std::ostream& sout);

    /// print basic info about job
    void PrintBasicV4(std::ostream& sout);

    /// print basic info about job
    void PrintBasicV3(std::ostream& sout);

    /// print basic info about job
    void PrintBasicV2(std::ostream& sout);

    /// print resources
    void PrintResourcesV4(std::ostream& sout);

    /// print resources
    void PrintResourcesV3(std::ostream& sout);

    /// print resources
    void PrintResourcesV2(std::ostream& sout);

    /// print executive part
    bool PrintExecV4(std::ostream& sout);

    /// print executive part
    bool PrintExecV3(std::ostream& sout);

    /// print executive part
    bool PrintExecV2(std::ostream& sout);

    /// get job main script name
    const CFileName GetMainScriptName(void);

    /// get list of external variables
    const CSmallString GetExternalVariables(void);

    /// get job title
    const CSmallString GetJobTitle(void);

    /// get job name
    const CSmallString GetJobName(void);

    /// get job name suffix
    const CSmallString GetJobNameSuffix(void);

    /// get job id
    const CSmallString GetJobID(void);

    /// get full job id (including server name)
    const CSmallString GetBatchJobID(void);

    /// get job key
    const CSmallString GetJobKey(void);

    /// get job main script stadard output file name
    const CFileName GetInfoutName(const CSmallString& favour);

    /// get job queue
    const CSmallString GetQueue(void);

    /// get num of CPUs
    int GetNumOfCPUs(void);

    /// get num of GPUs
    int GetNumOfGPUs(void);

    /// get num of nodes
    int GetNumOfNodes(void);

    /// return job exit code
    int GetJobExitCode(void);

    /// get job status from info file
    EJobStatus GetJobInfoStatus(void);

    /// get job status from batch system
    EJobStatus GetJobBatchStatus(void);

    /// get job status from batch system
    const CSmallString GetJobBatchStatusString(void);

    /// determine final job status
    EJobStatus GetJobStatus(void);

    /// get job batch comment
    const CSmallString GetJobBatchComment(void);

    /// return name of batch owner
    const CSmallString GetBatchUserOwner(void);

    /// is section defined?
    bool HasSection(const CSmallString& section);

    /// is section defined?
    bool HasSection(const CSmallString& section,CSmallTimeAndDate& tad);

    /// get job configuration item
    const CSmallString GetItem(const CSmallString& path,
                               const CSmallString& name,bool noerror=false);

    /// get job configuration item
    bool GetItem(const CSmallString& path,
                 const CSmallString& name,
                 CSmallString& value,bool noerror=false);

    /// set job configuration item
    void SetItem(const CSmallString& path,
                 const CSmallString& name,
                 const CSmallString& value);

    /// get job configuration item
    bool GetTime(const CSmallString& path,
                 const CSmallString& name,
                 CSmallTime& value,bool noerror=false);

    /// set job configuration item
    void SetTime(const CSmallString& path,
                 const CSmallString& name,
                 const CSmallTime& value);

    /// restore job env
    void RestoreEnv(void);

    /// prepare environment for pgo
    bool PrepareGoWorkingDirEnv(bool noterm);

    /// prepare environment for pgo
    bool PrepareGoInputDirEnv(void);

    /// prepare environment for psync
    bool PrepareSyncWorkingDirEnv(void);

    /// prepare environment for soft kill
    bool PrepareSoftKillEnv(void);

    /// restore job env IsInteractiveJobfor given element
    void RestoreEnv(CXMLElement* p_ele);

    /// get job last error
    const CSmallString GetLastError(void);

    /// get info file version
    CSmallString GetInfoFileVersion(void);

    /// get site name
    const CSmallString GetSiteName(void);

    /// get abs module used to submit the job
    const CSmallString GetABSModule(void);

    /// get server name
    const CSmallString GetServerName(void);

    /// get server name
    const CSmallString GetServerNameV2(void);

    //! get short server name
    const CSmallString GetShortServerName(void);

    /// get queued time
    const CSmallTime GetQueuedTime(void);

    /// get running time
    const CSmallTime GetRunningTime(void);

    /// get time of last change
    const CSmallTimeAndDate GetTimeOfLastChange(void);

    /// get beggining of the job or now
    const CSmallTimeAndDate GetBeginWallTime(void);

    /// get end of the job or now
    const CSmallTimeAndDate GetEndWallTime(void);

    /// get VNodes - populate Nodes with exec vnodes of the job
    bool GetVNodes(void);

// FS related ------------------------------------------------------------------
    /// get job machine
    const CSmallString GetInputMachine(void);

    /// get job path
    const CSmallString GetInputDir(void);

    /// get storage machine
    const CSmallString GetStorageMachine(void);

    /// get storage path
    const CSmallString GetStorageDir(void);

    /// get job workdir type
    const CSmallString GetWorkDirType(void);

    /// get job dataout mode
    const CSmallString GetDataOut(void);

    /// get job input directory - either PWD or CurrentDir
    static CFileName GetJobInputPath(void);

    /// is job dir local
    bool IsJobDirLocal(bool no_deep=false);

// -----------------------------------------------------------------------------
    /// is job in a collection registered in batch system?
    bool IsJobInCollectionFromBS(void);

    /// return collection ID
    const std::string GetCollectionIDFromBS(void);

    /// return collection name
    const std::string GetCollectionNameFromBS(void);

    /// return collection path
    const std::string GetCollectionPathFromBS(void);

// -----------------------------------------------------------------------------

// collections and special job types

    /// set simple job identification
    void SetSimpleJobIdentification(const CSmallString& name, const CSmallString& machine,
                                    const CSmallString& path);

    /// get number of jobs in recycle mode or 1 if general job
    int GetNumberOfRecycleJobs(void);

    /// get current recycle job or 1 if general job
    int GetCurrentRecycleJob(void);

    /// increment value INF_RECYCLE_CURRENT
    void IncrementRecycleStage(void);

    /// is info file loaded
    bool IsInfoFileLoaded(void);

    /// register ijob
    void RegisterIJob(const CSmallString& dir, const CSmallString& name, int ncpus);

    /// get number of ijobs
    int GetNumberOfIJobs(void);

    /// get ijob property - id counted from 1
    bool GetIJobProperty(int id,const CSmallString& name, CSmallString& value);

    /// set ijob property - id counted from 1
    void SetIJobProperty(int id,const CSmallString& name,const CSmallString& value);

    /// detect job type
    ERetStatus DetectJobType(std::ostream& sout,CSmallString job_type=CSmallString());

    /// is job interactive
    bool IsInteractiveJob(void);

    /// is job interactive terminal ready?
    bool IsTerminalReady(void);

    /// archive runtime files
    void ArchiveRuntimeFiles(const CSmallString& sformat);

    /// clean runtime files
    void CleanRuntimeFiles(void);

    /// is job in collections?
    bool IsJobInCollection(void);

// ------------------------------------------------------------------------------
// functionality moved from psubmit
    static bool SubmitJobFull(std::ostream& vout,std::vector<std::string>& args,
                             bool ignorertmf,bool allowallpath,bool expermode,
                             bool assumeyes, bool resubmitmode, bool verbose);
    static bool ExecPresubmitHook(void);

// section of private data -----------------------------------------------------
protected:
    bool            InfoFileLoaded;

    /// list nodes
    bool ListNodes(std::ostream& sout);

    /// list gpu nodes
    bool ListGPUNodes(std::ostream& sout);

    /// create section
    bool CreateSection(const CSmallString& section);

    /// destroy section
    void DestroySection(const CSmallString& section);

    /// get element by path
    CXMLElement* GetElementByPath(const CSmallString& p_path,bool create);

    /// find job configuration item
    CXMLElement* FindItem(CXMLElement* p_root,const char* p_name);


    /// set item from shell environment
    bool WriteInfo(const CSmallString& category,const CSmallString& name,
                   bool error_on_empty_value);

    /// check job name
    bool CheckJobName(std::ostream& sout);

    /// check job path
    const CSmallString JobPathCheck(const CSmallString& inpath,std::ostream& sout,bool allowallpaths);

    /// detect job project
    void DetectJobProject(void);

    /// detect job project
    CSmallString GetJobProject(const CFileName& dir,CSmallString& resources);

    /// detect job collection
    void DetectJobCollection(void);

    /// get full job script name
    const CFileName GetFullJobName(void);

    /// get item form job file
    bool GetJobFileConfigItem(const CSmallString& key,CSmallString& value);

    /// print information about job
    void PrintJobInfoV4(std::ostream& sout);

    /// print information about job
    void PrintJobInfoV3(std::ostream& sout);

    /// print information about job
    void PrintJobInfoV2(std::ostream& sout);

    /// print information about job
    void PrintJobInfoV1(std::ostream& sout);

    /// print information about job
    void PrintJobInfoCompactV4(std::ostream& sout,bool includepath,bool includecomment);

    /// print information about job
    void PrintJobInfoCompactV3(std::ostream& sout,bool includepath,bool includecomment);

    /// print information about job
    void PrintJobInfoCompactV2(std::ostream& sout,bool includepath,bool includecomment);

    /// print information about job
    void PrintJobInfoCompactV1(std::ostream& sout,bool includepath);

    /// print resource tokens
    void PrintResourceTokens(std::ostream& sout,const CSmallString& title,const CSmallString& res_list,const CSmallString& delim);

    /// prepare data about input directory - called by DecodeResources
    bool InputDirectoryV1(std::ostream& sout);
    bool InputDirectoryV2(std::ostream& sout);

    /// job permissions
    void FixJobPerms(void);
    void FixJobPermsJobDir(gid_t groupid,mode_t umask);
    void FixJobPermsJobData(gid_t groupid,mode_t umask);
    void FixJobPermsJobDataDir(CFileName& dir,const std::set<std::string>& exclusions,const gid_t groupid,
                                const mode_t umask,const int level);
    void FixJobPermsParent(gid_t groupid,mode_t umask);
    void FixJobPermsParent(const CFileName& dir,gid_t groupid,mode_t umask,bool& setgroup,bool& setumask);

    /// prepare job script with AMS registry
    bool PrepareJobScript(void);

    bool                                DoNotSave;

    // emit statistics
    void EmitJobSubmitAction(int flags);

    // job status --------------------------------------------------------------
public:
    CSmallString                        BatchServerName;
    CSmallString                        ShortServerName;
    EJobStatus                          BatchJobStatus;
    CSmallString                        BatchJobComment;
    std::map<std::string,std::string>   BatchVariables;
    CResourceList                       ResourceList;
    std::set<std::string>               ExecVNodes;         // unique list of vnodes
};

// -----------------------------------------------------------------------------

#endif
