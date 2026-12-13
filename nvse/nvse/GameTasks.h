#pragma once

#include "GameTypes.h"
#include "NiTypes.h"
#include "Bethesda/QueuedFileEntry.hpp"
#include "Bethesda/LockFreeMap.hpp"

class TESObjectREFR;
class TESModel;
class QueuedCharacter;
class TESNPC;
class BSFaceGenNiNode;
class BackgroundCloneThread;
class TESAnimGroup;
class BSFaceGenModel;
class QueuedChildren;
class QueuedReference;
class Character;
class AttachDistant3DTask;

class ModelLoader;

class NiNode;
class NiControllerSequence;
class RefNiRefObject;
class NiRefObject;
class RefNiObject;

class BSAnimGroupSequence;
struct BSAData;
class TESWorldSpace;

// 40
class QueuedReference : public QueuedFile {
public:
	QueuedReference();
	~QueuedReference();

	virtual void Unk_0B(void);			// Initialize validBip01Names (and cretae the 3D model ?)
	virtual void Unk_0C(void);
	virtual void Unk_0D(NiNode* arg0);
	virtual bool Unk_0E(void);
	virtual void Unk_0F(void);
	virtual void Unk_10(void);			// doesNothing

	TESObjectREFR* refr;				// 028
	RefNiRefObject* unk02C;			// OBSE QueuedChildren	* queuedChildren;	// 02C
	NiRefObject* unk030;			// 030
	NiRefObject* unk034;			// 034
	RefNiRefObject* unk038;			// 038
	uint32_t			unk03C;				// 03C uninitialized
};

class Model // NiObject
{
	const char* path;		// 004
	uint32_t		counter;	// 008
	NiNode* ninode;	// 00C
};

// 30
class QueuedTexture : public QueuedFileEntry {
public:
	QueuedTexture();
	~QueuedTexture();

	void* niTexture;	// 030
};

// 014
class KFModel {
	const char* path;					// 000
	BSAnimGroupSequence* controllerSequence;	// 004
	TESAnimGroup* animGroup;			// 008
	uint32_t				unk0C;					// 00C
	uint32_t				unk10;					// 010
};

// 30
class QueuedKF : public QueuedFileEntry {
public:
	QueuedKF();
	~QueuedKF();

	KFModel* kf;		// 030
	uint8_t		unk034;		// 034
	uint8_t		pad035[3];	// 035
};

// 040
class QueuedAnimIdle : public QueuedKF {
public:
	QueuedAnimIdle();
	~QueuedAnimIdle();

	ModelLoader* modelLoader;	// 038	Init"d by arg2
	RefNiObject* unk03C;		// 03C	Init"d by arg1
};

class AnimIdle;
class Animation;
class QueuedReplacementKFList;
class QueuedHelmet;
class BSFileEntry;
class LoadedFile;
class TESBoundObject;

// 1C
class ModelLoader {
public:
	ModelLoader();
	~ModelLoader();

	LockFreeMap<const char*, Model*>* modelMap;			// 00
	LockFreeMap<const char*, KFModel*>* kfMap;				// 04
	LockFreeMap<TESObjectREFR*, QueuedReference*>* refMap1;			// 08
	LockFreeMap<TESObjectREFR*, QueuedReference*>* refMap2;			// 0C
	LockFreeMap<AnimIdle*, QueuedAnimIdle*>* idleMap;			// 10
	LockFreeMap<Animation*, QueuedReplacementKFList*>* animMap;			// 14
	LockFreeMap<TESObjectREFR*, QueuedHelmet*>* helmetMap;			// 18
	void* attachQueue;		// 1C
	LockFreeMap<BSFileEntry*, QueuedTexture*>* textureMap;		// 20
	LockFreeMap<const char*, LoadedFile*>* fileMap;			// 24
	BackgroundCloneThread* bgCloneThread;		// 28

	static ModelLoader* GetSingleton();
	void QueueReference(TESObjectREFR* apRef, IO_TASK_PRIORITY aePriority, bool abAllowQueueReferenceQueuing);

	TESModel* GetModelForBoundObject(TESBoundObject* apBoundObject, TESObjectREFR* apRef);

	NiNode* LoadFile(const char* apPath, uint32_t  aeLODFadeMult = 0, bool abAssignShaders = true, bool abSuppressWarning = false, bool abKeepUV = false, bool abNoUseCountIncrease = false);

};