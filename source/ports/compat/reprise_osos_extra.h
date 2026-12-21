/* Generated from the RepriseOS SDK's osos-2.0.5.h (GPL-3.0): names the RevisionOS SDK's header lacks.
 * Same Apple firmware (osos 2.0.5): the linker symbols agree at every common name. */
#pragma once
#include <stdint.h>
void *ArtworkDatabase_Create(void *argument);
void *ArtworkImage_AddThumb(void *image, uint32_t format, uint32_t dimensions);
void *PhotoAlbum_Create(void *database, uint32_t id);
void *ArtworkDatabase_AddThumbLocationCache(void *database, uint32_t format);
int ArtworkThumb_ResolveFilePath(void *thumb, void *out_path, uint8_t *out_missing);
int ArtworkThumb_IsValid(const void *thumb);
int ArtworkImage_IsValid(const void *image);
int ArtworkDatabase_IsValid(const void *database);
void ArtworkDatabase_Destroy(void *database);
int Library_LoadArtworkDatabase(void *browser);
void Library_UnloadArtworkDatabase(void *browser);
void Library_SelectPhotoAlbum(void *browser, uint32_t kind, uint32_t index);
int Library_LoadPhotoDatabase(void *browser, uint32_t kind, const char *path);
void Library_UnloadPhotoDatabase(void *browser, uint32_t kind);
int PhotoAlbum_ReleaseImages(void *album, uint32_t first, uint32_t last);
int Audio_AcquirePCMWriteBuffer(void *manager, uint32_t queue, int16_t **out_pcm, int preserve_pointer);
void Audio_CommitPCMWriteBuffer(void *manager, uint32_t queue, uint32_t unused, int16_t *pcm, uint32_t frames, uint32_t unused2, uint32_t start_ms, uint32_t flags, uint32_t stream_id);
void *Audio_GetPCMBufferManager(void);
int DisplayPipe_SetBackgroundColor(void *display, uint32_t color);
int DisplayPipe_Init(void *display);
int FairPlay_VerifyGameFileAndCreateContext(uint32_t storage, const void *data, uint32_t bytes, const uint8_t *digest, const void *optional, const void *sinf, uint32_t sinf_bytes, void **context);
int FairPlay_DecryptBuffer(void *context, const void *input, void *output, uint32_t bytes);
int FairPlay_ReleaseContextAdapter(void *context);
int GameSystem_GetBatteryLevel(void);
void *Bitmap_ConstructWithBounds(void *bitmap, const int32_t *rect, uint32_t format, uint32_t a, uint32_t b, void *heap);
void Bitmap_AllocatePixels(void *bitmap, const int32_t *rect, uint32_t format, uint32_t a, uint32_t b);
int BitSet_Contains(const void *set, uint32_t word, uint32_t bit);
int UI_BuildFontGlyphs(void *preloader, uint32_t kind, int incremental);
void UI_PreloadScreenDefinitionGlyphs(void *preloader, uint32_t screen);
int GlyphCache_Build(void *cache, void *glyph_indices, uint32_t kind, int render);
void GlyphCache_PurgeStrikes(void *cache);
int GlyphCache_FreeStrike(void *cache, void *strike);
void FontCache_CloseAll(void);
void FontCache_CloseOpenFonts(void);
uint32_t FontCache_BuildAllGlyphs(uint32_t kind);
void *FontCache_GetOpenFonts(void);
void FontScaler_Init(void);
void *FT_Get_Module(void *library, const char *name);
uint32_t ScalableFont_GetGlyphIndex(void *font, uint32_t character);
int ScalableFont_GetGlyphMetrics(void *font, uint32_t index, void *out);
int ScalableFont_RenderGlyph(void *font, uint32_t unused, uint32_t index, uint8_t *dest, uint32_t stride);
void *BitSet_Init(void *set, uint32_t capacity, uint32_t tag);
void BitSet_Clear(void *set);
void BitSet_Set(void *set, uint32_t bit, int value);
void *BitSet_AddUtf8(void *set, const char *text);
void ImportGlyphFields_AddUtf16(void *fields, uint32_t field, const uint16_t *text, uint32_t count);
void SelectionModel_StartGlyphPreload(void *model, int deferred);
int SelectionModel_GlyphsReady(void *model);
int SelectionModel_ScrollView(void *model, uint32_t view_id, int delta);
int SelectionModel_ScrollViewInLayout(void *model, void *layout, uint32_t view_id, int delta);
uint32_t InputWheel_ConvertPosition(uint32_t touch);
void InputWheel_ConsumeMotion(int32_t *out_delta, uint32_t *out_flags, uint32_t *out_touch_count);
void InputWheel_ConsumeMotionAndExtra(int32_t *out_delta, uint32_t *out_flags, uint32_t *out_touch_count);
int EventManager_PostMessage(const void *message, int priority_queue);
void *EventManager_AllocEvent(void);
void EventManager_FreeEvent(void *event);
uint32_t EventManager_CountFreeEvents(void);
int MediaListSelection_GetIndexedProperty(void *selection, uint32_t type, uint32_t property, int row, uintptr_t *out);
void *MediaListSelection_Destroy(void *selection);
void *MediaPlayer_GetItemInterface(void);
void MediaPlayer_ReleaseLists(void *player);
int MediaPlayer_RestoreLists(void *player);
int NowPlayingModel_GetProperty(void *model, uint32_t type, uint32_t property, uintptr_t *out);
void MediaItem_RecordPlay(struct MediaItem *item);
void MediaItem_RecordSkip(struct MediaItem *item);
uint32_t MediaItem_IsCompilation(struct MediaItem *item);
void MediaItem_GetAlbum(struct MediaItem *item, struct NativeString *out);
void MediaItem_GetArtist(struct MediaItem *item, struct NativeString *out);
void MediaList_InvalidateOrderCacheIfMode(struct MediaList *list, uint32_t order_mode);
void *MediaList_CopyOrderIndex(struct MediaList *list, uint32_t order_mode);
void MediaOrder_Free(void *order);
void MediaList_InvalidateAllOrderCaches(struct MediaList *list);
void MediaList_SortOrderIndex(struct MediaList *list, void *index, uint32_t order_mode);
uint32_t ITunesDB_MapSortType(uint32_t sort_type);
int ITunesDB_ImportPlaylistOrderIndex(void *reader, struct MediaList *list, uint32_t *buffer, uint32_t byte_count);
void *MediaList_CopyEntryTree(struct MediaEntry *entry, struct MediaList *destination, void *cursor, uint32_t argument);
struct MediaEntry *MediaList_AllocateEntry(struct MediaList *list);
struct MediaEntry *MediaList_AddRecordEntry(struct MediaList *list, void *record, void *cursor);
void MediaList_LinkEntryAfterCursor(struct MediaEntry *entry, void *cursor, uint32_t invalidate_all);
void *MediaEntry_GetRecord(struct MediaEntry *entry);
void SongRecord_PostChanged(void *record, uint32_t unused, uint32_t mask_low, uint32_t mask_high);
uint32_t TrackData_SetChanged(void *track_data, uint32_t changed);
void Notifier_Post(void *notifier, uint32_t code, void *a, void *b, void *c);
int Notifier_Init(void *notifier);
int Notifier_AddReceiver(void *notifier, void *receiver);
int Receiver_Init(void *receiver, void *callback, void *context);
void *MediaOrder_Allocate(uint32_t capacity);
void *MediaOrder_Copy(const void *order);
int MediaList_BuildEntryOrderIndex(struct MediaList *list, uint32_t order);
int MediaList_InitializeStorage(struct MediaList *list);
int MediaList_Create(void *track_data, uint32_t kind, uint32_t flags, uint32_t argument, struct MediaList **out_list);
struct MediaEntry *MediaList_AddRecordFromPath(struct MediaList *list, void *path, void *cursor, uint32_t flags);
int VoiceMemos_AddRecording(void *browser, void *path, const uint16_t *name, uint32_t length_ms);
void *GameAudio_AddFile(void *browser, void *path, uint32_t unused, uint32_t length_ms);
void *TrackData_CreateFileRecord(void *track_data, void *path, uint32_t flags);
void *SongRecord_CopyToTrackData(void *record, void *track_data);
int MediaList_IsValid(const struct MediaList *list);
uint32_t MediaBrowser_HasListMatchCache(struct MediaList *list, void *browser);
int MediaEntry_WalkSubtree(struct MediaEntry *entry, void *callback, void *argument);
int MediaOrder_AppendEntryCallback(struct MediaEntry *entry, void *order);
int MediaList_DestroyEntryCallback(struct MediaEntry *entry, const uint8_t *argument);
int MediaList_CompareEntriesBySortFields(void *left, void *right, void *context);
void MediaEntry_Unlink(struct MediaEntry *entry, uint32_t invalidate_all);
void *MediaEntry_DetachFromRecord(struct MediaEntry *entry, uint32_t release, uint32_t post);
void MediaEntry_RemoveChildren(struct MediaEntry *entry);
struct MediaEntry *MediaEntry_FindGroupById(struct MediaEntry *entry, uint32_t group_id);
int MediaEntry_IsAncestorOf(struct MediaEntry *group, struct MediaEntry *entry);
struct MediaEntry *MediaList_GetEntryByEntryOrderIndex(struct MediaList *list, uint32_t order_mode, uint32_t reverse, uint32_t index);
void MediaBrowser_AcceptAllListEntries(void *browser, struct MediaList *list, uint32_t order_mode, uint32_t reverse);
struct MediaEntry *MediaList_AddGroupEntry(struct MediaList *list, const uint16_t *name, void *cursor);
int MediaEntry_SetName(struct MediaEntry *entry, const uint16_t *name);
uint32_t MediaList_GetMusicTrackCount(struct MediaList *list, uint32_t force);
uint32_t MediaList_GetVideoTrackCount(struct MediaList *list, uint32_t force);
void MediaList_ClearGroupIds(struct MediaList *list);
void TrackData_ClearImportIds(void *track_data);
int MediaList_RebuildMediaKinds(struct MediaList *list);
int Library_BuildFilteredPlaylists(void *browser);
int MediaBrowser_BuildPodcastRows(void *browser, uint32_t force);
uint32_t MediaBrowser_CountPodcastRows(void *browser, uint32_t force);
int MediaBrowser_BuildKind22Rows(void *browser, uint32_t force);
uint32_t MediaBrowser_CountKind22Rows(void *browser, uint32_t force);
int MediaBrowser_BuildAudiobooks(void *browser);
uint32_t MediaBrowser_CountAudiobooks(void *browser);
int OnTheGo_RestoreFromFile(void *track_data, struct MediaList *list, uint32_t unused, uint32_t db_time, const uint16_t *path);
int Library_AddList(void *browser, struct MediaList *list);
int Library_RemoveList(void *browser, struct MediaList *list);
void MediaList_PostAdded(struct MediaList *list);
int OnTheGo_WriteSavedPlaylistInfo(void *browser, uint32_t index);
int OnTheGo_SaveAsPlaylist(void *browser, const void *name, uint32_t index);
int Genius_SavePlaylist(struct MediaList *list, struct MediaList **out_list, uint32_t index, int copy);
void MediaList_SetShuffle(struct MediaList *list, uint32_t shuffle, uint32_t flag);
void MediaList_SetRepeatMode(struct MediaList *list, uint32_t mode);
struct MediaEntry *MediaList_FindRecordEntryInSubtree(struct MediaEntry *subtree, void *record);
void App_RefreshSongCount(void *app);
int App_FinishLibraryLoad(void *app);
int LibraryBrowser_Reset(void *model);
void SearchService_SetKindMode(void *service, uint32_t mode);
void SearchService_RequestStop(void *service);
int SearchService_RequestQuery(void *service);
void SearchService_CancelQuery(void *service);
void SearchService_SelectAlbum(void *value_out, void *service, int row);
void SearchService_HelperThread(void *service);
int SearchService_CountResults(void *service);
void MediaList_Destroy(struct MediaList *list, uint32_t flags);
void ArtworkSession_SetCacheLimit(void *session, uint32_t limit, uint32_t bytes);
void ArtworkSession_Delete(void *session);
int MediaPlayer_IsPlaying(void *player);
int MediaPlayer_IsPaused(void *player);
void NowPlayingModel_RestartIdleTimer(void *model);
void NowPlayingModel_HandleIdleTimer(void *model, int flag);
void *ListArtworkSession_Get(void);
int ListArtworkSession_SetSource(void *session, uint32_t selector);
int ArtworkSession_GetImage(void *session, void *out_image, int index, uint8_t *out_available, int format);
int Genius_StartForItem(void *genius, struct MediaItem *item);
void Genius_Load(void *genius);
void Genius_GetVersionLimits(void *genius, uint32_t *out);
uint64_t MediaItem_GetGeniusId(struct MediaItem *item);
void *TrackData_FindRecordByGeniusId(void *track_data, uint32_t unused, uint64_t genius_id);
void *GeniusDatabase_Get(void);
const char *ExtrasDatabase_GetPath(void *database);
void *GeniusQueries_Create(void *queries);
void *GeniusQueries_ReadConfig(void *statement, uint32_t *out_bytes, uint32_t *out_version);
void *GeniusHost_Create(void);
uint64_t GeniusLib_NextTrack(void *generator);
int GeniusLib_GetVersionLimits(uint32_t *limits);
void *GeniusLib_Inflate(const void *data, uint32_t bytes, uint32_t growth);
int TrackData_IsValid(const void *track_data);
int OnTheGo_WritePlaylistInfo(void *browser, const char *path);
int ITunesDB_ImportPlaylistDataset(void *reader);
int ITunesDB_ReadImportBytes(void *reader, void *destination, uint32_t bytes);
int TrackData_InitializeStorage(void *track_data);
int TrackData_BuildRecordIndex(void *track_data);
void TrackData_FreeRecordIndex(void *track_data);
void *TrackData_FindRecordByTrackId(void *track_data, uint32_t track_id);
int TrackData_GetRecordIndexByDbid(void *track_data, const void *record);
void TrackData_LinkRecord(void *record);
void SongRecord_Destroy(void *record);
void SongRecord_ReleaseStrings(void *record);
int SongRecord_EnsurePrivateExtension(void *record);
int SongRecord_CopyStrings(void *source, void *destination, uint32_t skip_empty);
int SongRecord_StorePath(void *record, const char *path, int32_t bytes);
int MP4File_ReadLyrics(void *file, void **out_data, uint32_t *out_bytes);
int Id3File_ReadLyrics(void *file, void **out_data, uint32_t *out_bytes);
int TrackData_Create(void *database, uint32_t kind, void **out_track_data);
void MediaBrowser_CopyMatchingEntry(void *browser, struct MediaList *source, uint32_t order_mode, uint32_t reverse, uint32_t filtered_index, struct MediaList *destination);
void MediaBrowser_ClearGenres(void *browser);
void MediaBrowser_ClearComposers(void *browser);
void MediaBrowser_ClearPodcasts(void *browser);
void MediaBrowser_ClearSeries(void *browser);
void MediaBrowser_ClearSeasons(void *browser);
void MediaBrowser_ClearKind22(void *browser);
void App_ResetLibraryRefs(void *app);
void ListArtworkSession_Destroy(void);
void *BlockCacheClients_Get(void);
void BlockCacheClients_Suspend(void *clients, uint8_t keep);
void BlockCacheClients_Resume(void *clients);
int MediaBrowser_ReadSongReleaseDate(void *browser, int index, void *date);
int MediaBrowser_ReadSongPlayed(void *browser, int index, uint8_t *played);
int MediaBrowser_ReadSongTitle(void *browser, int index, uint16_t *counted_out);
int MediaBrowser_IsSongNowPlaying(void *browser, int index, uint8_t *now_playing);
uint32_t MediaBrowser_BuildAlbums(void *browser);
uint32_t MediaBrowser_BuildCompilationAlbums(void *browser);
uint32_t MediaBrowser_BuildMergedAlbums(void *browser);
int MediaBrowser_ReadAlbumJumpLabel(void *browser, int index, uint16_t *counted_out);
void *MediaJumpIndex_Allocate(uint32_t capacity);
int MediaBrowser_SelectArtistIndex(void *browser, int index);
int MediaBrowser_Initialize(void *browser, uint8_t kind);
uint32_t MediaBrowser_CountSongs(void *browser);
int MediaBrowser_FindSongRowByDbid(void *browser, uint32_t unused, uint64_t dbid);
int OnTheGo_AddSelection(void *browser, int row, void *source_list);
int MediaBrowser_AddToOnTheGo(void *browser, int row);
int Genius_AddRowToOnTheGo(void *controller, int row);
void MediaListController_AddBrowserToOnTheGo(void *controller, int row, int save);
int MediaList_AppendSelection(void *destination_view, void *browser, int row, void *source_list, uint32_t order_mode, uint32_t reverse);
void MediaBrowser_SetOrderSelector(void *browser, uint32_t selector);
void MediaBrowser_SetOrderFlag(void *browser, uint8_t flag);
uint8_t MediaBrowser_GetOrderFlag(void *browser);
int MediaBrowser_SetKindMasks(void *browser, uint32_t include_kinds, uint32_t exclude_kinds);
uint32_t MediaKind_FromGameMediaKind(uint32_t game_kinds);
uint32_t MediaBrowser_BuildGenres(void *browser);
uint32_t MediaBrowser_BuildComposers(void *browser);
int MediaBrowser_SelectGenreIndex(void *browser, int index);
int MediaBrowser_SelectComposerIndex(void *browser, int index);
int MediaBrowser_SelectCompilations(void *browser);
int MediaBrowser_ReadGenreName(void *browser, int index, uint16_t *counted_out);
int MediaBrowser_ReadComposerName(void *browser, int index, uint16_t *counted_out);
int MediaBrowser_ReadSongJumpLabel(void *browser, int index, uint16_t *counted_out);
void LibraryBrowser_CopySongJumpLabel(void *model, int index, struct NativeString *out);
int SongRecord_GetTitleView(void *record, void **data, uint32_t *units);
int SongRecord_GetAlbumView(void *record, void **data, uint32_t *units);
int SongRecord_GetArtistView(void *record, void **data, uint32_t *units);
int SongRecord_GetDisplayArtistView(void *record, void **data, uint32_t *units);
int SongRecord_GetGenreView(void *record, void **data, uint32_t *units);
void AlbumGroupVector_InsertRange(void *vector, void *position, const void *begin, const void *end);
void *LibraryBrowser_Init(void *model, uint8_t item_flags, uint32_t ownership);
void LibraryBrowser_ReadSongItem(void *out, void *model, int index);
void *SearchService_Create(void *memory);
void SearchService_Prepare(void *service);
void SearchService_ResetBrowser(void *service);
int SearchService_RunQuery(void *service);
int SearchService_IsBusy(void *service);
void *SearchResults_Create(void *memory, uint32_t songs, uint32_t artists, uint32_t albums);
uint32_t SearchController_Deactivate(void *controller, uint32_t leaving);
int SearchController_AddRowToOnTheGo(void *controller, int row);
int SearchController_PlayRow(void *controller, int row);
int MediaBrowser_SelectListIndex(void *browser, uint32_t index);
uint32_t LibraryBrowser_BuildAlbums(void *model);
uint32_t LibraryBrowser_BuildSongs(void *model);
uint32_t LibraryBrowser_BuildArtists(void *model);
void LibraryBrowser_GetAlbumValue(void *value, void *model, int index);
void LibraryBrowser_SelectAlbumValue(void *model, const void *value);
void LibraryBrowser_CopyAlbumName(void *model, int index, struct NativeString *out);
void LibraryBrowser_GetOwnerAlbumArtwork(void *artwork_out, void *model, uint32_t index);
void LibraryBrowser_CopyAlbumJumpLabel(void *model, int index, struct NativeString *out);
int PlayCounts_Write(void *browser);
int PlayCounts_Read(void *browser);
struct MediaEntry *SongRecord_FindEntryInList(void *record, struct MediaList *list);
int SongRecord_IsInList(void *record, struct MediaList *list);
int MediaPlayer_HandlePlaybackEvent(void *player, void *event);
void App_RefreshLibraryCounts(void *app);
void *FixedPool_Allocate(void *pool);
void FixedPool_Free(void *pool, void *slot);
void FixedPool_FreeChunk(void *chunk);
void FixedPool_Destroy(void *pool);
int FixedPool_IsValid(const void *pool);
void *HeapBuffer_Create(uint32_t bytes);
void *HeapBuffer_CreateUnzeroed(uint32_t bytes);
uint32_t HeapBuffer_GetLength(const void *buffer);
int HeapBuffer_Resize(void *buffer, uint32_t bytes);
int HeapBuffer_Grow(void **buffer, int32_t delta);
void HeapBuffer_Destroy(void *buffer);
void Memory_Zero(void *destination, int32_t bytes);
void MMU_MapSections(uint32_t virtual_first, uint32_t virtual_last, uint32_t physical, uint32_t flags);
int MMU_InvalidateTlb(void);
void MemoryWindow_Reserve(uint32_t heap_base, uint32_t *heap_bytes);
void MemoryWindow_Map(void *window);
void MemoryWindow_Restore(void);
uint32_t Battery_GetChargeFraction(void);
int Battery_IsHighLoadActive(void);
uint32_t Power_GetChargeUiState(void);
uint32_t BatteryGauge_GetLevel(void *gauge, int allow_drop);
void PowerController_SetSleepAfterWake(void *controller);
void PowerController_WaitAwake(void);
void TaskMessage_PostBeginFlagged(uint32_t client);
void System_SaveAll(void *browser);
void System_ReleaseVolumesForDiskMode(void);
void App_SetDiskModeFlag(void *app, int on);
void TaskMessage_PostKind3(uint32_t client);
void TaskMessage_PostKind5(void);
void TaskMessage_PostKind6(void);
void AudioMixer_EnterDiskMode(void);
void AudioMixer_ExitDiskMode(void);
int DiskMode_ClientsAllowRequest(void);
int DiskMode_ClientsAllowEntry(void);
void Hibernate_Resume(void);
void Hibernate_RestoreIram(void);
void Hibernate_Enter(int power_off);
void App_ShowDiskModeScreen(void *app);
void *LoadProgress_Get(void);
void LoadProgress_Reset(void *progress);
void LoadProgress_SumWeights(void *progress);
void LoadProgress_BeginStage(void *progress, uint32_t stage);
void LoadProgress_Report(void *progress, uint32_t stage, int value);
void LoadProgress_Step(void *progress, uint32_t stage);
void LoadProgress_FinishStage(void *progress);
void LoadProgress_SetFileWeight(uint32_t stage, const void *path);
int App_CancelLoadingForDiskMode(void *app);
void App_RefreshAfterDiskMode(void *app);
void App_PrepareDiskMode(void *app);
uint32_t App_SetDiskModeState(void *app, uint32_t state);
void *BankResourceService_Construct(void *service, void *parent);
int BankResourceService_GetResource(void *service, uint32_t type, uint32_t id, void **out);
void BankResourceService_RegisterBank(void *service, uint32_t code, void *bank, int select);
void BankResourceService_SelectBank(void *service, uint32_t code);
int BankResourceService_SetResource(void *service, uint32_t type, uint32_t id, const void *data, uint32_t bytes);
void KeyedArray_Add(void *array, uint32_t key, uint32_t value);
void *KeyedArray_Construct(void *array);
int KeyedArray_Find(void *array, uint32_t key, uint32_t *out);
void KeyedArray_Get(void *array, uint32_t key, uint32_t *value);
void KeyedArray_Remove(void *array, uint32_t key);
void KeyedArray_Set(void *array, uint32_t key, uint32_t value);
int LanguageBanks_Build(void *banks);
void *LanguageBanks_Construct(void *banks);
void *LanguageBanks_Create(void);
void *LanguageBanks_Get(void);
void LanguageBanks_Register(void *banks, void *service);
void *LanguageResourceService_Construct(void *service, void *parent);
int LanguageResourceService_GetResource(void *service, uint32_t type, uint32_t id, void **out);
void LanguageResourceService_SelectLanguage(void *service, uint32_t code);
void LocaleDateTime_Load(void *service, const void *resource, void *out);
void *ResourceBank_ConstructRom(void *bank, const void *image, uint32_t bytes);
void *Source_LoadDescriptors(uint32_t resource_id);
void *ResourceService_GetResource(void *service, uint32_t type, uint32_t id);
void Heap_FreeIfSet(void *allocation);
void *Heap_Allocate(uint32_t byte_count);
void *Heap_AllocateWithTag(uint32_t byte_count, uint32_t tag);
void Heap_FreeWithTag(void *allocation, uint32_t tag);
void *Runtime_Malloc(uint32_t byte_count);
void Runtime_Free(void *allocation);
void *Runtime_Realloc(void *allocation, uint32_t byte_count);
void *Runtime_OperatorNewChecked(uint32_t byte_count);
void Mutex_InitRecursiveCore(void *mutex, void *attributes);
void Lock_Init(void *lock);
void Lock_Acquire(void *lock);
void Lock_Release(void *lock);
void Lock_Destroy(void *lock);
uint32_t U32Vector_Size(const void *vector);
void SilverGlobalController_HandleMikeyCenterDoubleClick(void *controller);
void SilverGlobalController_HandleMikeyCenterTripleClick(void *controller);
int SilverGlobalController_HandleNext(void *controller);
int SilverGlobalController_HandlePrevious(void *controller);
int File_GetStat(void *path, void *stat, uint16_t *out);
int ATA_ReadSectors(void *drive, uint32_t lba, uint32_t count, void *buffer);
int ATA_WriteSectors(void *drive, uint32_t lba, uint32_t count, const void *buffer);
void ATA_SetupDma(void *drive, const void *buffer, uint32_t sectors, int write, int mode);
int ATA_Open(uint32_t unit, void **out_drive);
int ATA_ReadRegister(volatile const uint8_t *reg, uint32_t *out_value);
int ATA_WaitNotBusy(void *drive, uint32_t milliseconds);
int Disk_InitAndOpen(uint32_t init_a, uint32_t init_b);
void DateTime_FromFat(uint32_t fat_date, uint32_t fat_time, void *out);
void DateTime_FromHfs(uint32_t hfs_seconds, void *out, int local);
int DateTime_ToUnixSeconds(const void *date, int unused);
uint32_t ITunesDB_GetFileTime(void);
void Preferences_MarkPlayCountsDirty(void *preferences);
uint8_t Preferences_GetPlayCountsDirty(void *preferences);
void Preferences_ClearPlayCountsDirty(void *preferences);
uint32_t PreferencesService_Get60BC(void *service);
struct NativePath *NativePath_InitFromString(struct NativePath *path, const struct NativeString *string);
int File_RenameNativePaths(struct NativePath *source, struct NativePath *destination, uint32_t volume);
void *Thread_GetCurrentPthread(void);
int KernelLock_Wait(int *handle);
int TimeZone_GetOffsetMinutes(uint32_t zone_id);
int TimeZone_IsDSTActive(uint32_t zone_id);
void *FileVolumeTable_Get(void);
int FileVolumeTable_IsMounted(void *table, uint32_t index);
void *FileVolume_GetNull(void);
void *FileVolumeRef_Init(void *ref, uint32_t index, uint8_t flag);
void *FileVolumeRef_Destroy(void *ref);
int FileVolume_DrainAndFlush(void *volume, void *ref);
int FileVolume_Flush(uint32_t index);
int FileVolume_Unmount(uint32_t index);
int Library_MountBuiltInVolume(void);
int FileHandle_ReadDefault(void *handle, uint32_t byte_count, void *buffer, uint32_t *out_count);
int FileHandle_WriteDefault(void *handle, uint32_t byte_count, const void *buffer, uint32_t *out_count);
void SettingsModel_SetLanguage(void *model, uint32_t menu_index);
void SettingsModel_ApplyLanguage(void *model, uint32_t preference);
uint8_t Settings_GetEUVolumeLimit(void *browser);
void Settings_SetEUVolumeLimit(void *browser, uint32_t enabled);
int Settings_ToggleRecommendedVolumeLimit(void *controller, uint32_t argument);
int Settings_HandleLanguage(void *controller);
int EULimitConfirmation_Activate(void *controller);
int EULimitConfirmation_HandleEvent(void *controller, void *event);
int EULimitConfirmation_ApplyChoice(void *controller, void *event);
char *SettingsModel_GetLanguageName(void *model, uint32_t index);
int SettingsModel_GetPackedLanguageCode(void *model);
struct NativeString *NativeString_InitCopy(struct NativeString *string, const struct NativeString *source);
int SongText_CompareUtf16WithOptions(void *collation, const uint16_t *left, uint32_t left_units, const uint16_t *right, uint32_t right_units, uint32_t options);
int StringCache_AcquireReadAccess(void *cache);
int StringCache_ReleaseReadAccess(void *cache);
int StringCache_IsValid(const void *cache);
int StringCache_Destroy(void *cache);
int StringCache_Initialize(void *cache, uint32_t flags, const char *name);
int StringCache_Insert(void *cache, const void *data, uint32_t bytes, uint32_t *out_token);
int StringCache_CopyToken(void *source_cache, uint32_t token, void *destination_cache, uint32_t *out_token);
void StringCache_Compact(void *cache, int force);
uint32_t StringCache_GetUsedBytes(const void *cache);
int StringCache_ReplaceToken(void *cache, const void *data, uint32_t bytes, uint32_t *token);
int StringCache_TrimData(void *cache);
int StringCache_CopyCountedUtf16(void *cache, uint32_t token, uint16_t *counted_out);
int StringCache_FinalizeAll(void);
void *TextMenuRow_Initialize(void *row, int submenu);
void View_DecodeEdgeConstraint(const int32_t *descriptor_edge, int32_t *constraint);
void View_SetEdgeConstraints(void *view, const int32_t *constraints, int relayout);
void View_UpdatePendingBounds(void *view);
void View_SetBounds(void *view, const int32_t *rect, int invalidate);
void View_CenterInParent(void *view);
void View_RequestLayout(void *view);
void View_SetWidth(void *view, int width);
void View_SetHeight(void *view, int height);
int View_WidthFollowsContent(void *view);
int View_HeightFollowsContent(void *view);
int View_IsVisible(void *view);
void CompositeView_FitChildren(void *view);
void CompositeView_DrawClipped(void *view, void *draw_argument, const int32_t *clip);
void PowerStatusView_OnNotify(void *view);
void View_GetLocalBounds(void *view, int32_t *rect);
void View_GetWindowBounds(void *view, int32_t *rect);
void View_BindGraphicsContextToBounds(void *view, void *context);
void *Window_CreateBitmapSurface(void *window, void *bitmap);
void Window_CreateBackBitmap(void *window);
void Window_CreateBitmap(void *window);
void ProgressBar_Draw(void *view, void *draw_argument, const int32_t *clip);
void ProgressBarStyle8_Draw(void *view, void *draw_argument, const int32_t *clip);
int QuickScrollModel_AddGlyphs(void *model, uint32_t property, void *glyph_set);
void QuickScrollModel_SetText(void *model, int visible, const struct NativeString *text);
void QuickScrollModel_ShowDigitsImage(void *model, int visible, int suppress);
uint32_t QuickScroll_ClassifyLabel(const struct NativeString *label);
int QuickScrollList_StepGroup(void *list, int direction);
void CoverFlowModel_SelectAlbum(void *model, int row);
int CoverFlowModel_GetIndexedProperty(void *model, uint32_t type, uint32_t property, uint32_t index, uintptr_t *out);
void MainMediaMenu_InvalidateLibraryBrowserCache(void *controller);
uint32_t MainMediaMenu_ConfigureLibraryBrowser(void *controller, uint32_t include_kinds, uint32_t exclude_kinds, int reset, uint32_t grouping, uint32_t sort, uint32_t option);
int ArtistsController_SelectRow(void *controller, int index, int reset_selection);
int ComposersController_SelectRow(void *controller, int index, int reset_selection);
int SongList_ViewAlbum(void *controller);
int SongList_ViewArtist(void *controller);
int MainMenu_Activate(void *controller, int entering);
int MusicMenu_Activate(void *controller, int entering);
int AlbumsController_ApplyRequestedAlbum(void *controller, int entering);
int ArtistsController_ApplyRequestedArtist(void *controller, int entering);
int Timer_IsRunning(void *timer);
void Navigator_PopToScreen(uint32_t screen_id, uint32_t push_history, uint32_t skip_history);
void Navigator_PopToMainScreenOnly(void);
void *DiskModeModel_Create(void *memory);
int DiskModeModel_GetProperty(void *model, uint32_t type, uint32_t property, uintptr_t *out);
void DiskModeModel_SetProgressMaximum(int maximum);
void DiskModeModel_SetProgressValue(int value);
void DiskModeModel_NotifyProgress(void);
void DiskModeModel_NotifySyncArrows(void *model);
void DiskModeModel_NotifyText(void *model);
void DiskModeModel_NoteActivity(void *unused, int busy);
int DiskModeModel_IsBusy(void *model);
void *DiskModeController_CreateNamed(const char *name);
void *DiskModeController_CreateScreen(const char *name, uint32_t screen_id, uint32_t layout_id, uint32_t transition);
void *DiskModeController_Construct(void *memory, const char *name);
void DiskModeController_SwitchToConnected(void *controller);
int DiskModeController_ShowConnected(void);
void DiskModeController_ShowDisconnected(void);
void DiskModeController_ShowLoading(void);
void DiskModeController_StartSyncing(void *controller, int busy);
int DiskModeController_ShouldSync(void *controller);
void DiskModeController_HandleActivity(void);
void DiskModeController_HandleBusyActivity(void);
void ScreenController_StartTimer(void *controller, uint32_t milliseconds);
void ScreenController_RestartTimer(void *controller);
void ScreenController_StopTimer(void *controller);
int CoverFlowScreen_HandleEvent(void *controller, void *event);
int CoverFlowController_TransitionEnded(void *controller, uint8_t show_reason);
uint32_t CoverFlowController_Deactivate(void *controller, uint32_t leaving);
void UI_FinishTransition(void *manager, uint32_t serial);
void UI_RemovePendingAnimation(void *manager, uint32_t animation_id);
void AnimationScheduler_ReapFinished(void *scheduler);
void BitmapView_SizeToBitmap(void *view);
void BitmapView_InvalidateBitmap(void *view);
void UI_AnimateInstanceIn(void *manager, void *instance, int popping, int transition_5, uint32_t old_kind, uint32_t new_kind);
void UI_AnimateInstanceOut(void *manager, void *instance, int popping, int transition_5, uint32_t old_kind, uint32_t new_kind);
void UI_ShowInstanceView(void *manager, void *view, int after_slides);
void UI_HideInstanceView(void *manager, void *view, int after_slides);
void UI_StartPendingAnimations(void *manager);
void UI_SlideLayerIn(void *manager, void *view, uint32_t layer, int from_left, int own_layer);
void UI_SlideLayerOut(void *manager, void *view, uint32_t layer, int to_left, int own_layer, int ease_in);
void UI_SlideStatusBarChildren(void *manager, void *view, int from_above, int by_height);
void UI_SlideStatusBarChildrenOut(void *manager, void *view, int upward);
void *ScreenDefinition_GetOrInsertLayout(void *definition, uint32_t layout_id);
int TemplateView_HandleInput(void *view, void *event);
int TemplateView_HandleWheel(void *view, void *wheel_event);
int TemplateView_ScrollParent(void *view, int delta);
void View_Offset(void *view, int dx, int dy);
void View_OffsetBounds(void *view, int dx, int dy, int adjust_offsets);
void View_OffsetChildren(void *view, int dx, int dy);
void View_Reload(void *view);
void View_ReloadTree(void *view);
void View_ScrollBy(void *view, int dx, int dy, int redraw, void *child);
void View_ScrollChildren(void *view, int dx, int dy, int redraw, void *child);
void NavigatorProperties_SetPointer(void *properties, void *key, void *value);
void *NavigatorProperties_GetPointer(void *properties, void *key);
void MarqueeTextView_SetText(void *view, const char *text);
void OptionBarView_SetSelected(void *bar, uint32_t index);
void GeniusSliderView_DrawLabel(void *view, void *context, const int32_t *rect);
void *MediaArtworkProvider_Construct(void *provider);
void MediaArtworkProvider_LoadShowcases(void *provider);
void MediaArtworkProvider_ApplyShowcaseBudgets(void *provider, uint32_t slot);
void MediaArtworkProvider_ShrinkShowcases(void *provider, uint32_t slot);
void MediaArtworkShowcaseWindow_Next(void *window);
void MediaArtworkProvider_UnloadShowcases(void *provider);
void MediaArtworkProvider_SetAlbumSource(void *provider, void *source_ref);
void MediaArtworkProvider_StopShowcases(void *provider);
void MediaArtworkProvider_CancelPaging(void *provider);
void MediaArtworkProvider_Stop(void *provider);
void MediaArtworkProvider_SelectSlot(void *provider, uint32_t slot);
void *MediaArtworkProvider_GetShowcase(void *provider, uint32_t slot);
void MediaArtworkProvider_PageSlot(void *provider, uint32_t slot, int advance, uint32_t period_ms);
int MediaArtworkShowcase_HasAlbums(const void *showcase);
void MediaArtworkShowcase_ResizeAlbums(void *albums, uint32_t count, const void *fill);
void *MediaArtworkShowcaseWindow_Construct(void *window);
void *MediaArtworkAlbumSource_GetSlot(void *source, uint32_t slot);
void MediaArtworkAlbumSource_AddAlbum(void *source, uint32_t slot, uint32_t album_id);
void *MediaArtworkAlbumSourceRef_Init(void *reference, void *source, int synchronized);
void *MediaArtworkAlbumSourceRef_Get(void *reference);
void *MediaArtworkAlbumSourceRef_Assign(void *destination, void *source);
void MediaArtworkAlbumSourceRef_Release(void *reference);
void *AlarmsService_Get(void);
void AlarmsService_SelectSleepTimer(void *service, uint32_t choice);
void *ScreenLockService_Get(void);
int ScreenLockService_GetFocusedDigit(void *service);
uint32_t Kernel_GetCurrentTask(void);
void Kernel_SetPriority(uint32_t task, uint32_t priority);
void PCMDecoder_ScheduleNext(void *decoder);
int PCMDecoder_WaitForWork(void *decoder);
void Semaphore_Post(void *semaphore);
#define ADDR_ArtworkDatabase_Create 0x08053298
#define ADDR_ArtworkImage_AddThumb 0x08053234
#define ADDR_PhotoAlbum_Create 0x080530d4
#define ADDR_ArtworkDatabase_AddThumbLocationCache 0x0805313c
#define ADDR_ArtworkThumb_ResolveFilePath 0x08047504
#define ADDR_ArtworkThumb_IsValid 0x0804cd58
#define ADDR_ArtworkImage_IsValid 0x0804cd30
#define ADDR_ArtworkDatabase_IsValid 0x0804cd80
#define ADDR_ArtworkDatabase_Destroy 0x0803e1dc
#define ADDR_Library_LoadArtworkDatabase 0x0804d384
#define ADDR_Library_UnloadArtworkDatabase 0x08039e64
#define ADDR_Library_SelectPhotoAlbum 0x0805b874
#define ADDR_Library_LoadPhotoDatabase 0x0804d848
#define ADDR_Library_UnloadPhotoDatabase 0x08039eb8
#define ADDR_PhotoAlbum_ReleaseImages 0x08061144
#define ADDR_Audio_AcquirePCMWriteBuffer 0x0820250c
#define ADDR_Audio_CommitPCMWriteBuffer 0x08202564
#define ADDR_Audio_GetPCMBufferManager 0x08202454
#define ADDR_DisplayPipe_SetBackgroundColor 0x08144818
#define ADDR_FairPlay_VerifyGameFileAndCreateContext 0x082cdef4
#define ADDR_FairPlay_DecryptBuffer 0x080632a4
#define ADDR_FairPlay_ReleaseContextAdapter 0x0804bbbc
#define ADDR_GameSystem_GetBatteryLevel 0x082bdd28
#define ADDR_Bitmap_ConstructWithBounds 0x08103c90
#define ADDR_Bitmap_AllocatePixels 0x081039c8
#define ADDR_UI_PreloadScreenGlyphs 0x081af324
#define ADDR_Layout_PreloadGlyphs 0x081d6624
#define ADDR_TextView_PreloadGlyphs 0x0817b3c0
#define ADDR_BitSet_Contains 0x0829b908
#define ADDR_UI_BuildFontGlyphs 0x081af248
#define ADDR_UI_PreloadScreenDefinitionGlyphs 0x081af798
#define ADDR_TextView_PreloadDateFormatGlyphs 0x0819cf64
#define ADDR_DateFormat_AddGlyphs 0x08290ee8
#define ADDR_GlyphCache_Build 0x081041a4
#define ADDR_GlyphCache_PurgeStrikes 0x08104c6c
#define ADDR_GlyphCache_FreeStrike 0x08104bfc
#define ADDR_GlyphCache_Contains 0x0828e890
#define ADDR_FontCache_CloseAll 0x0826c120
#define ADDR_FontCache_CloseOpenFonts 0x0826c0a8
#define ADDR_FontCache_BuildAllGlyphs 0x0826bdb4
#define ADDR_FontCache_GetOpenFonts 0x0826be2c
#define ADDR_FontCache_FindBuiltin 0x0826bd04
#define ADDR_FontCache_Resolve 0x0826ba3c
#define ADDR_FontCache_FindScaled 0x0826be88
#define ADDR_FontCache_CreateScaled 0x0826b94c
#define ADDR_FontCache_ScanDirectory 0x0826bbd0
#define ADDR_FontCache_AddFile 0x0826c02c
#define ADDR_ScaledFontEntry_Close 0x0818eb0c
#define ADDR_ScalableFont_BuildGlyphs 0x08291240
#define ADDR_ScalableFont_RenderGlyph 0x082913cc
#define ADDR_ScalableFont_Close 0x08123670
#define ADDR_ScalableFont_Open 0x081235d4
#define ADDR_ScalableFont_GetGlyphSet 0x0829149c
#define ADDR_ScalableFont_GetGlyphIndex 0x08291190
#define ADDR_ScalableFont_GetGlyphMetrics 0x08291520
#define ADDR_FontFile_Open 0x08193244
#define ADDR_FontFile_Release 0x08193204
#define ADDR_FontFile_Construct 0x08193350
#define ADDR_FontFile_Destroy 0x081933a4
#define ADDR_FontFile_GetFace 0x081931f0
#define ADDR_FontScaler_Init 0x081235a8
#define ADDR_FT_Get_Module 0x0804161c
#define ADDR_BitSet_Init 0x0826b22c
#define ADDR_BitSet_Clear 0x0826b1b0
#define ADDR_BitSet_Set 0x0826b0ec
#define ADDR_BitSet_AddUtf8 0x0826b294
#define ADDR_ImportGlyphFields_Get 0x081c34dc
#define ADDR_ImportGlyphFields_AddUtf16 0x081c346c
#define ADDR_ImportGlyphFields_GetField 0x081c3510
#define ADDR_ImportGlyphFields_Release 0x081c3528
#define ADDR_SelectionModel_StartGlyphPreload 0x0817d5f0
#define ADDR_SelectionModel_GlyphPreloadStep 0x0817dc20
#define ADDR_SelectionModel_GlyphsReady 0x0817da70
#define ADDR_SelectionModel_ScrollView 0x0817cee8
#define ADDR_SelectionModel_ScrollViewInLayout 0x0817d870
#define ADDR_InputWheel_ConvertPosition 0x080a7bec
#define ADDR_InputWheel_ConsumeMotion 0x080dae38
#define ADDR_InputWheel_ConsumeMotionAndExtra 0x080d1a78
#define ADDR_InputWheel_NotifyMotion 0x0807c9f4
#define ADDR_InputWheel_PostNotification 0x08056a10
#define ADDR_EventManager_PostMessage 0x08121764
#define ADDR_EventManager_ForwardMessage 0x081213a4
#define ADDR_EventManager_Init 0x0812113c
#define ADDR_EventManager_AllocEvent 0x081212b8
#define ADDR_EventManager_FreeEvent 0x081214d4
#define ADDR_EventManager_CountFreeEvents 0x08121734
#define ADDR_MediaListSelection_GetIndexedProperty 0x0816a04c
#define ADDR_MediaListSelection_Destroy 0x0816d508
#define ADDR_MediaPlayer_GetItemInterface 0x0824ff20
#define ADDR_MediaPlayer_ReleaseLists 0x08171640
#define ADDR_MediaPlayer_RestoreLists 0x08171648
#define ADDR_NowPlayingModel_GetProperty 0x081eda2c
#define ADDR_NowPlayingModel_HandleEvent 0x081efe74
#define ADDR_MediaItem_RecordPlay 0x08266880
#define ADDR_MediaItem_RecordSkip 0x082668fc
#define ADDR_MediaItem_IsCompilation 0x08299cf8
#define ADDR_MediaItem_GetAlbum 0x0829a2d4
#define ADDR_MediaItem_GetArtist 0x0829a824
#define ADDR_MediaList_InvalidateOrderCacheIfMode 0x08059a6c
#define ADDR_MediaList_CopyOrderIndex 0x0803c92c
#define ADDR_MediaOrder_Free 0x0803e4b0
#define ADDR_MediaList_InvalidateAllOrderCaches 0x080d7160
#define ADDR_MediaList_SortOrderIndex 0x08094148
#define ADDR_ITunesDB_MapSortType 0x080cbb14
#define ADDR_ITunesDB_ImportPlaylistOrderIndex 0x080b3428
#define ADDR_MediaList_CopyEntryTree 0x080c6a68
#define ADDR_MediaList_AllocateEntry 0x080833ec
#define ADDR_MediaList_AddRecordEntry 0x0803115c
#define ADDR_MediaList_LinkEntryAfterCursor 0x08088fc0
#define ADDR_MediaEntry_GetRecord 0x0804959c
#define ADDR_SongRecord_PostChanged 0x080524e8
#define ADDR_TrackData_SetChanged 0x0805ccb0
#define ADDR_Notifier_Post 0x0805bd1c
#define ADDR_Notifier_Init 0x0803c834
#define ADDR_Notifier_AddReceiver 0x08050d84
#define ADDR_Receiver_Init 0x0803c7e0
#define ADDR_MediaList_HandleTrackDataEvent 0x080bbbe4
#define ADDR_TrackData_HandleListEvent 0x080c140c
#define ADDR_MediaBrowser_HandleListEvent 0x080d1924
#define ADDR_MediaList_CompareEntryField 0x080d1760
#define ADDR_MediaOrder_Allocate 0x080cde78
#define ADDR_MediaOrder_Copy 0x080cf86c
#define ADDR_MediaList_BuildEntryOrderIndex 0x080d1670
#define ADDR_MediaList_InitializeStorage 0x080c0398
#define ADDR_MediaList_Create 0x080534bc
#define ADDR_MediaList_AddRecordFromPath 0x08031030
#define ADDR_VoiceMemos_AddRecording 0x08030fc8
#define ADDR_GameAudio_AddFile 0x08031070
#define ADDR_TrackData_CreateFileRecord 0x0805f798
#define ADDR_SongRecord_CopyToTrackData 0x0805f80c
#define ADDR_MediaList_IsValid 0x08056520
#define ADDR_MediaBrowser_HasListMatchCache 0x08049858
#define ADDR_MediaEntry_WalkSubtree 0x080607d0
#define ADDR_MediaOrder_AppendEntryCallback 0x080d92fc
#define ADDR_MediaList_DestroyEntryCallback 0x080dbb94
#define ADDR_MediaList_CompareEntriesBySortFields 0x080d88c0
#define ADDR_MediaEntry_Unlink 0x0809cd34
#define ADDR_MediaEntry_DetachFromRecord 0x080cfa44
#define ADDR_MediaEntry_RemoveChildren 0x080cd844
#define ADDR_MediaEntry_FindGroupById 0x080cd9bc
#define ADDR_MediaEntry_IsAncestorOf 0x08056714
#define ADDR_MediaList_GetEntryByEntryOrderIndex 0x0804791c
#define ADDR_MediaBrowser_AcceptAllListEntries 0x08051e90
#define ADDR_MediaList_AddGroupEntry 0x0803c878
#define ADDR_MediaEntry_SetName 0x0805c328
#define ADDR_MediaList_GetMusicTrackCount 0x0803c148
#define ADDR_MediaList_GetVideoTrackCount 0x0803c188
#define ADDR_MediaList_ClearGroupIds 0x08061338
#define ADDR_TrackData_ClearImportIds 0x08061370
#define ADDR_MediaList_RebuildMediaKinds 0x0806292c
#define ADDR_Library_BuildFilteredPlaylists 0x080bf8b4
#define ADDR_MediaBrowser_BuildPodcastRows 0x08092d64
#define ADDR_MediaBrowser_CountPodcastRows 0x08049328
#define ADDR_MediaBrowser_BuildKind22Rows 0x080930f0
#define ADDR_MediaBrowser_CountKind22Rows 0x0804940c
#define ADDR_MediaBrowser_BuildAudiobooks 0x0809f66c
#define ADDR_MediaBrowser_CountAudiobooks 0x08049024
#define ADDR_OnTheGo_RestoreFromFile 0x080a014c
#define ADDR_GeniusPlaylist_RestoreFromFile 0x080a02f4
#define ADDR_Library_AddList 0x08031254
#define ADDR_Library_RemoveList 0x08054708
#define ADDR_Library_CollectTopLevelPlaylists 0x08133800
#define ADDR_DemoMode_PlayDemoSong 0x080f3d48
#define ADDR_MediaList_PostAdded 0x08045f60
#define ADDR_OnTheGo_WriteSavedPlaylistInfo 0x080b4048
#define ADDR_OnTheGo_SaveAsPlaylist 0x0805ad58
#define ADDR_Genius_SavePlaylist 0x08121dac
#define ADDR_MediaList_SetShuffle 0x0805c4c8
#define ADDR_MediaList_SetRepeatMode 0x0805c464
#define ADDR_MediaList_FindRecordEntryInSubtree 0x080cfc48
#define ADDR_App_RefreshSongCount 0x08106c38
#define ADDR_App_FinishLibraryLoad 0x08109bac
#define ADDR_LibraryBrowser_Reset 0x0813137c
#define ADDR_SearchService_SetKindMode 0x08127818
#define ADDR_SearchService_RequestStop 0x08127fe8
#define ADDR_SearchService_RequestQuery 0x08128248
#define ADDR_SearchService_CancelQuery 0x08128018
#define ADDR_SearchService_SelectAlbum 0x08128fe0
#define ADDR_SearchService_HelperThreadEntry 0x0812836c
#define ADDR_SearchService_HelperThread 0x081284dc
#define ADDR_SearchService_PublishResults 0x08128980
#define ADDR_SearchService_CountResults 0x081276cc
#define ADDR_MediaList_Destroy 0x0803e300
#define ADDR_ArtworkSession_SetCacheLimit 0x08221a48
#define ADDR_ArtworkSession_Delete 0x08222280
#define ADDR_MediaPlayer_IsPlaying 0x08172554
#define ADDR_MediaPlayer_IsPaused 0x08172460
#define ADDR_NowPlayingModel_RestartIdleTimer 0x081ed9f0
#define ADDR_NowPlayingModel_ObserveInput 0x081ed870
#define ADDR_NowPlayingModel_HandleIdleTimer 0x081eedf4
#define ADDR_ListArtworkSession_Get 0x0820068c
#define ADDR_ListArtworkSession_SetSource 0x082006f4
#define ADDR_ArtworkSession_GetImage 0x082168f0
#define ADDR_Genius_StartForItem 0x08122088
#define ADDR_Genius_Load 0x08191d9c
#define ADDR_Genius_GetVersionLimits 0x08191d48
#define ADDR_MediaItem_GetGeniusId 0x0829acd8
#define ADDR_TrackData_FindRecordByGeniusId 0x08045db8
#define ADDR_GeniusDatabase_Get 0x081eaf84
#define ADDR_ExtrasDatabase_GetPath 0x08295764
#define ADDR_GeniusQueries_Create 0x0814f254
#define ADDR_GeniusQueries_ReadConfig 0x0814eff8
#define ADDR_GeniusQueries_ReadMetadata 0x0814f0fc
#define ADDR_GeniusQueries_ReadSimilarities 0x0814f1a4
#define ADDR_GeniusHost_Create 0x0814f32c
#define ADDR_GeniusPlaylistBuilder_Start 0x0816435c
#define ADDR_GeniusPlaylistBuilder_Fill 0x08164574
#define ADDR_GeniusPlaylistBuilder_AddNext 0x08164760
#define ADDR_GeniusMix_Start 0x081abc00
#define ADDR_GeniusLib_CreateSession 0x082c16d4
#define ADDR_GeniusLib_CreatePlaylist 0x082c1720
#define ADDR_GeniusLib_CreateMixPlaylist 0x082c13c0
#define ADDR_GeniusLib_NextTrack 0x082c1730
#define ADDR_GeniusLib_GetVersionLimits 0x082c1744
#define ADDR_GeniusLib_Inflate 0x082c1548
#define ADDR_GeniusSession_ParseConfig 0x0825f3d0
#define ADDR_GeniusSession_FetchMetadata 0x0825ee10
#define ADDR_GeniusSession_FetchSimilarities 0x0825f608
#define ADDR_TrackData_IsValid 0x0805fc08
#define ADDR_OnTheGo_WritePlaylistInfo 0x08063770
#define ADDR_GeniusPlaylist_WriteFile 0x080aa4c0
#define ADDR_ITunesDB_ImportPlaylistDataset 0x0808979c
#define ADDR_ITunesDB_ImportString 0x080b34fc
#define ADDR_ITunesDB_ReadImportBytes 0x08068fd4
#define ADDR_TrackData_InitializeStorage 0x080c77a0
#define ADDR_TrackData_BuildRecordIndex 0x08092b54
#define ADDR_TrackData_FreeRecordIndex 0x080d7efc
#define ADDR_TrackData_FindRecordByTrackId 0x08045ea0
#define ADDR_TrackData_GetRecordIndexByDbid 0x0804a780
#define ADDR_TrackData_LinkRecord 0x08074728
#define ADDR_SongRecord_Destroy 0x080bb178
#define ADDR_SongRecord_ReleaseStrings 0x080bfb00
#define ADDR_SongRecord_EnsurePrivateExtension 0x08031450
#define ADDR_SongRecord_CopyStrings 0x0805ff40
#define ADDR_SongRecord_StorePath 0x080dc4c8
#define ADDR_MP4File_ReadLyrics 0x08202784
#define ADDR_Id3File_ReadLyrics 0x0815cb9c
#define ADDR_TrackData_Create 0x0803cd24
#define ADDR_MediaBrowser_CopyMatchingEntry 0x0803b2a8
#define ADDR_MediaBrowser_ClearGenres 0x0804e9c0
#define ADDR_MediaBrowser_ClearComposers 0x0804e970
#define ADDR_MediaBrowser_ClearPodcasts 0x080b3300
#define ADDR_MediaBrowser_ClearSeries 0x0804eb54
#define ADDR_MediaBrowser_ClearSeasons 0x0804eacc
#define ADDR_MediaBrowser_ClearKind22 0x080b3394
#define ADDR_App_ResetLibraryRefs 0x08109174
#define ADDR_ListArtworkSession_Destroy 0x082006fc
#define ADDR_BlockCacheClients_Get 0x081afe58
#define ADDR_BlockCacheClients_Suspend 0x081afc18
#define ADDR_BlockCacheClients_Resume 0x081afb0c
#define ADDR_MediaBrowser_ReadSongReleaseDate 0x08047e6c
#define ADDR_MediaBrowser_ReadSongPlayed 0x080484f8
#define ADDR_MediaBrowser_ReadSongTitle 0x080485ac
#define ADDR_MediaBrowser_IsSongNowPlaying 0x08048674
#define ADDR_MediaBrowser_BuildAlbums 0x08048f98
#define ADDR_MediaBrowser_BuildCompilationAlbums 0x08049080
#define ADDR_MediaBrowser_BuildMergedAlbums 0x080490e0
#define ADDR_MediaBrowser_ReadAlbumJumpLabel 0x08047aa0
#define ADDR_MediaJumpIndex_Allocate 0x0805366c
#define ADDR_MediaBrowser_SelectArtistIndex 0x0805b5ac
#define ADDR_MediaBrowser_Initialize 0x080d0050
#define ADDR_MediaBrowser_CountSongs 0x080493e8
#define ADDR_MediaBrowser_FindSongRowByDbid 0x0804a050
#define ADDR_OnTheGo_AddSelection 0x0807c758
#define ADDR_MediaBrowser_AddToOnTheGo 0x08056e3c
#define ADDR_Genius_AddRowToOnTheGo 0x0821cdd0
#define ADDR_MediaListController_AddBrowserToOnTheGo 0x0820f924
#define ADDR_MediaList_AppendSelection 0x0827a96c
#define ADDR_MediaBrowser_SetOrderSelector 0x0805ce08
#define ADDR_MediaBrowser_SetOrderFlag 0x0805ce00
#define ADDR_MediaBrowser_GetOrderFlag 0x0804edb0
#define ADDR_MediaBrowser_SetKindMasks 0x080c10a0
#define ADDR_MediaKind_FromGameMediaKind 0x080b57d4
#define ADDR_MediaBrowser_BuildGenres 0x08049288
#define ADDR_MediaBrowser_BuildComposers 0x080490b8
#define ADDR_MediaBrowser_SelectGenreIndex 0x0805b6e8
#define ADDR_MediaBrowser_SelectComposerIndex 0x0805b668
#define ADDR_MediaBrowser_SelectCompilations 0x0805b634
#define ADDR_MediaBrowser_ReadGenreName 0x08047f64
#define ADDR_MediaBrowser_ReadComposerName 0x08047dac
#define ADDR_MediaBrowser_ReadSongJumpLabel 0x0804860c
#define ADDR_LibraryBrowser_CopySongJumpLabel 0x08132d84
#define ADDR_SongRecord_GetTitleView 0x0804abec
#define ADDR_SongRecord_GetAlbumView 0x0804a828
#define ADDR_SongRecord_GetArtistView 0x0804a874
#define ADDR_SongRecord_GetDisplayArtistView 0x0804aa10
#define ADDR_SongRecord_GetGenreView 0x0804ab08
#define ADDR_MediaPlayer_PlayBrowserSelection 0x08170c1c
#define ADDR_MediaPlayer_RebuildPlaybackListFromBrowser 0x0816f2b4
#define ADDR_AlbumGroupVector_InsertRange 0x083d8954
#define ADDR_LibraryBrowser_ReadSongItem 0x08130f04
#define ADDR_SearchService_Create 0x08129134
#define ADDR_SearchService_Prepare 0x08128124
#define ADDR_SearchService_ResetBrowser 0x08128f1c
#define ADDR_SearchService_RunQuery 0x08126b90
#define ADDR_SearchService_InsertTopResult 0x08129040
#define ADDR_SearchService_IsBusy 0x08126b74
#define ADDR_SearchResults_Create 0x08164df4
#define ADDR_SearchService_SetResults 0x08128ec8
#define ADDR_SearchController_Activate 0x08125c14
#define ADDR_SearchController_Deactivate 0x08125d20
#define ADDR_SearchController_AddRowToOnTheGo 0x08126604
#define ADDR_SearchController_PlayRow 0x081266a0
#define ADDR_SearchService_GetIndexedProperty 0x08128a90
#define ADDR_SearchModule_PrepareService 0x080f8eb4
#define ADDR_SearchModule_ReloadService 0x080f8e04
#define ADDR_MediaBrowser_SelectListIndex 0x0805b8a0
#define ADDR_LibraryBrowser_BuildAlbums 0x08130e20
#define ADDR_LibraryBrowser_BuildSongs 0x08130e3c
#define ADDR_LibraryBrowser_BuildArtists 0x08130e44
#define ADDR_LibraryBrowser_GetAlbumValue 0x08130e4c
#define ADDR_LibraryBrowser_SelectAlbumValue 0x08130fec
#define ADDR_LibraryBrowser_CopyAlbumName 0x08132508
#define ADDR_LibraryBrowser_GetOwnerAlbumArtwork 0x08132c28
#define ADDR_LibraryBrowser_CopyAlbumJumpLabel 0x08132d1c
#define ADDR_PlayCounts_Write 0x080b3d70
#define ADDR_PlayCounts_Read 0x080a9e48
#define ADDR_SongRecord_FindEntryInList 0x08045d64
#define ADDR_SongRecord_IsInList 0x0804ed9c
#define ADDR_MediaPlayer_HandlePlaybackEvent 0x08172894
#define ADDR_App_RefreshLibraryCounts 0x081067cc
#define ADDR_FixedPool_Allocate 0x08052f6c
#define ADDR_FixedPool_Free 0x0803dfdc
#define ADDR_FixedPool_FreeChunk 0x080cd91c
#define ADDR_FixedPool_Destroy 0x0803e06c
#define ADDR_FixedPool_IsValid 0x080c739c
#define ADDR_HeapBuffer_Create 0x080522c0
#define ADDR_HeapBuffer_CreateUnzeroed 0x0805225c
#define ADDR_HeapBuffer_GetLength 0x0805221c
#define ADDR_HeapBuffer_Resize 0x080523c0
#define ADDR_HeapBuffer_Grow 0x08052334
#define ADDR_HeapBuffer_Destroy 0x08052178
#define ADDR_Memory_Zero 0x08052104
#define ADDR_MMU_MapSections 0x0805c24c
#define ADDR_MMU_InvalidateTlb 0x0802cddc
#define ADDR_MMU_Setup 0x22004554
#define ADDR_MemoryWindow_Reserve 0x0809707c
#define ADDR_MemoryWindow_Map 0x0808f960
#define ADDR_MemoryWindow_Restore 0x0807dc10
#define ADDR_Battery_GetChargeFraction 0x08046624
#define ADDR_Battery_IsHighLoadActive 0x08047480
#define ADDR_Power_GetChargeUiState 0x080498b8
#define ADDR_BatteryGauge_GetLevel 0x081dc03c
#define ADDR_PowerController_SetSleepAfterWake 0x0819bc44
#define ADDR_PowerController_ObserveInput 0x0819b10c
#define ADDR_PowerController_HandleWheelEvent 0x0819b5b8
#define ADDR_PowerController_WaitAwake 0x080bd4d0
#define ADDR_TaskMessage_PostBeginFlagged 0x0803d188
#define ADDR_System_ReleaseVolumesForDiskMode 0x08059658
#define ADDR_App_SetDiskModeFlag 0x0810b69c
#define ADDR_TaskMessage_PostKind3 0x0803d000
#define ADDR_TaskMessage_PostKind5 0x0803cf18
#define ADDR_TaskMessage_PostKind6 0x0803cf74
#define ADDR_AudioMixer_EnterDiskMode 0x081a661c
#define ADDR_AudioMixer_ExitDiskMode 0x081a667c
#define ADDR_DiskMode_ClientsAllowRequest 0x081c79e4
#define ADDR_DiskMode_ClientsAllowEntry 0x081c7acc
#define ADDR_Hibernate_Resume 0x080d257c
#define ADDR_Hibernate_WriteHeader 0x080bf17c
#define ADDR_Hibernate_RestoreIram 0x080aa3d4
#define ADDR_Hibernate_Enter 0x080a12d8
#define ADDR_App_ShowDiskModeScreen 0x08109684
#define ADDR_LoadProgress_Get 0x081f04b4
#define ADDR_LoadProgress_Reset 0x081f0544
#define ADDR_LoadProgress_SumWeights 0x081f0440
#define ADDR_LoadProgress_BeginStage 0x081f03ec
#define ADDR_LoadProgress_Report 0x081f047c
#define ADDR_LoadProgress_Step 0x081f0470
#define ADDR_LoadProgress_FinishStage 0x081f04f0
#define ADDR_LoadProgress_SetFileWeight 0x080a1240
#define ADDR_App_CancelLoadingForDiskMode 0x0810c0a8
#define ADDR_App_RefreshAfterDiskMode 0x0810921c
#define ADDR_App_PrepareDiskMode 0x0810a3c0
#define ADDR_App_SetDiskModeState 0x08109cc8
#define ADDR_BankResourceService_Construct 0x08193f74
#define ADDR_BankResourceService_GetResource 0x08193ea4
#define ADDR_BankResourceService_RegisterBank 0x08193e6c
#define ADDR_BankResourceService_SelectBank 0x08193f34
#define ADDR_BankResourceService_SetResource 0x08193edc
#define ADDR_KeyedArray_Add 0x0810377c
#define ADDR_KeyedArray_Construct 0x0810391c
#define ADDR_KeyedArray_Find 0x081036dc
#define ADDR_KeyedArray_Get 0x08103798
#define ADDR_KeyedArray_Remove 0x08103880
#define ADDR_KeyedArray_Set 0x081037c0
#define ADDR_LanguageBanks_Build 0x08195e5c
#define ADDR_LanguageBanks_Construct 0x081964d0
#define ADDR_LanguageBanks_Create 0x08195e2c
#define ADDR_LanguageBanks_Get 0x081957fc
#define ADDR_LanguageBanks_Register 0x08195810
#define ADDR_LanguageResourceService_Construct 0x08122e88
#define ADDR_LanguageResourceService_GetResource 0x08122cfc
#define ADDR_LanguageResourceService_SelectLanguage 0x08122df0
#define ADDR_LocaleDateTime_Load 0x080c7a88
#define ADDR_ResourceBank_ConstructRom 0x08112420
#define ADDR_Source_LoadDescriptors 0x0817a50c
#define ADDR_ResourceService_GetResource 0x08268b64
#define ADDR_Heap_FreeIfSet 0x0803e69c
#define ADDR_Heap_Allocate 0x08052324
#define ADDR_Heap_AllocateWithTag 0x080e085c
#define ADDR_Heap_FreeWithTag 0x080dcb50
#define ADDR_Runtime_Malloc 0x08023ed4
#define ADDR_Runtime_Free 0x08023ef0
#define ADDR_Runtime_Realloc 0x08023f14
#define ADDR_Runtime_OperatorNewChecked 0x0825d5fc
#define ADDR_Mutex_InitRecursiveCore 0x08258afc
#define ADDR_Lock_Init 0x08069668
#define ADDR_Lock_Acquire 0x08074788
#define ADDR_Lock_Release 0x08074864
#define ADDR_Lock_Destroy 0x08074814
#define ADDR_U32Vector_Size 0x083ce718
#define ADDR_SilverGlobalController_HandleMikeyCenterDoubleClick 0x081c6314
#define ADDR_SilverGlobalController_HandleMikeyCenterTripleClick 0x081c6348
#define ADDR_SilverGlobalController_HandleNext 0x081c39b8
#define ADDR_SilverGlobalController_HandlePrevious 0x081c4f68
#define ADDR_File_GetStat 0x0804fa34
#define ADDR_FatVolume_GetTimes 0x081b2668
#define ADDR_HfsVolume_GetTimes 0x081b4070
#define ADDR_ATA_ReadSectors 0x08362f1c
#define ADDR_ATA_WriteSectors 0x083638ec
#define ADDR_ATA_SetupDma 0x0808748c
#define ADDR_ATA_Open 0x08362d18
#define ADDR_ATA_ReadRegister 0x080b07e4
#define ADDR_ATA_WaitNotBusy 0x080ccd48
#define ADDR_Disk_InitAndOpen 0x082b36b0
#define ADDR_DateTime_FromFat 0x0809f90c
#define ADDR_DateTime_FromHfs 0x0809fb30
#define ADDR_DateTime_ToUnixSeconds 0x08088dfc
#define ADDR_ITunesDB_GetFileTime 0x080471ac
#define ADDR_Preferences_MarkPlayCountsDirty 0x080537c8
#define ADDR_Preferences_GetPlayCountsDirty 0x08060604
#define ADDR_Preferences_ClearPlayCountsDirty 0x08059a60
#define ADDR_PreferencesService_Get60BC 0x08168574
#define ADDR_NativePath_InitFromString 0x0826fc94
#define ADDR_File_RenameNativePaths 0x080e9d4c
#define ADDR_Thread_GetCurrentPthread 0x08099044
#define ADDR_KernelLock_Wait 0x08098e58
#define ADDR_TimeZone_GetOffsetMinutes 0x080f4ed0
#define ADDR_TimeZone_IsDSTActive 0x080f5080
#define ADDR_FileVolumeTable_Get 0x0813f6f8
#define ADDR_FileVolumeTable_IsMounted 0x0813f788
#define ADDR_FileVolumeTable_Lookup 0x0813f79c
#define ADDR_FileVolumeTable_Mount 0x0813f82c
#define ADDR_FileVolume_GetNull 0x0813f69c
#define ADDR_FileVolumeRef_Init 0x0817faac
#define ADDR_FileVolumeRef_Destroy 0x0817fae4
#define ADDR_FileVolume_DrainAndFlush 0x0828dc30
#define ADDR_FileVolume_Flush 0x0806aaa4
#define ADDR_FileVolume_Unmount 0x080c8704
#define ADDR_FileVolume_Mount 0x080718e8
#define ADDR_FileVolume_MountIfMissing 0x080bb9b8
#define ADDR_Library_MountBuiltInVolume 0x080585a0
#define ADDR_FileHandle_ReadDefault 0x0826eeb0
#define ADDR_FileHandle_WriteDefault 0x0826f394
#define ADDR_Settings_RegisterControllerFactories 0x08167508
#define ADDR_SettingsModel_SetLanguage 0x081e226c
#define ADDR_SettingsModel_ApplyLanguage 0x081e38a8
#define ADDR_Settings_GetEUVolumeLimit 0x0804b06c
#define ADDR_Settings_SetEUVolumeLimit 0x0805ce10
#define ADDR_Settings_ToggleRecommendedVolumeLimit 0x0821e714
#define ADDR_Settings_HandleLanguage 0x0821e360
#define ADDR_EULimitConfirmation_Create 0x08223210
#define ADDR_EULimitConfirmation_CreateForScreen 0x082232f8
#define ADDR_EULimitConfirmation_Activate 0x0822322c
#define ADDR_EULimitConfirmation_HandleEvent 0x08223350
#define ADDR_EULimitConfirmation_ApplyChoice 0x08223264
#define ADDR_SettingsModel_GetLanguageName 0x081e1ea8
#define ADDR_SettingsModel_GetPackedLanguageCode 0x081e3b4c
#define ADDR_NativeString_InitCopy 0x0826ddd8
#define ADDR_SongText_CompareUtf16WithOptions 0x0803a5b4
#define ADDR_StringCache_AcquireReadAccess 0x08083330
#define ADDR_StringCache_ReleaseReadAccess 0x08094920
#define ADDR_StringCache_IsValid 0x0809c8e8
#define ADDR_StringCache_Destroy 0x08093328
#define ADDR_StringCache_Initialize 0x08092fa8
#define ADDR_StringCache_Insert 0x080bac60
#define ADDR_StringCache_CopyToken 0x080b39fc
#define ADDR_StringCache_Compact 0x0809b698
#define ADDR_StringCache_GetUsedBytes 0x080c75d0
#define ADDR_StringCache_ReplaceToken 0x080aa034
#define ADDR_StringCache_TrimData 0x0806b270
#define ADDR_StringCache_CopyCountedUtf16 0x080b2a90
#define ADDR_StringCache_FinalizeAll 0x080d799c
#define ADDR_TextMenuRow_Initialize 0x0820f2c4
#define ADDR_View_DecodeEdgeConstraint 0x0826797c
#define ADDR_View_SetEdgeConstraints 0x082641dc
#define ADDR_View_UpdatePendingBounds 0x08263f98
#define ADDR_View_SetBounds 0x08265b30
#define ADDR_View_CenterInParent 0x08263334
#define ADDR_View_RequestLayout 0x082644c4
#define ADDR_View_SetWidth 0x08264074
#define ADDR_View_SetHeight 0x08264208
#define ADDR_View_WidthFollowsContent 0x08298f2c
#define ADDR_View_HeightFollowsContent 0x08298f6c
#define ADDR_View_IsVisible 0x082990d8
#define ADDR_CompositeView_FitChildren 0x0814d634
#define ADDR_CompositeView_DrawClipped 0x0814da34
#define ADDR_PowerStatusView_OnNotify 0x08193be4
#define ADDR_PowerStatusView_vtable 0x08992924
#define ADDR_PowerStatusView_Instances 0x08aeda7c
#define ADDR_BatteryGauge_State 0x089d8470
#define ADDR_BatteryGauge_LowOverride 0x089d35b7
#define ADDR_View_GetLocalBounds 0x08298f04
#define ADDR_View_GetWindowBounds 0x08298fe8
#define ADDR_View_BindGraphicsContextToBounds 0x082654e8
#define ADDR_Window_CreateBitmapSurface 0x08283e50
#define ADDR_Window_CreateBackBitmap 0x08283644
#define ADDR_Window_CreateBitmap 0x082830f8
#define ADDR_ProgressBar_Draw 0x08205530
#define ADDR_ProgressBarStyle8_Draw 0x0820938c
#define ADDR_TextViewTimer_ObserveInput 0x0819cdd8
#define ADDR_MarqueeTextView_SetText 0x081a8a14
#define ADDR_QuickScrollModel_Construct 0x0814fb04
#define ADDR_QuickScrollModel_AddGlyphs 0x08292910
#define ADDR_QuickScrollModel_GetProperty 0x0814f7e0
#define ADDR_QuickScrollModel_SetText 0x0814f94c
#define ADDR_QuickScrollModel_ShowDigitsImage 0x0814f9d0
#define ADDR_QuickScroll_ClassifyLabel 0x080cffd0
#define ADDR_QuickScrollList_Update 0x0827e428
#define ADDR_QuickScrollList_StepGroup 0x0827cc00
#define ADDR_CoverFlowModel_Construct 0x082751f4
#define ADDR_CoverFlowModel_SelectAlbum 0x08274e94
#define ADDR_CoverFlowModel_GetIndexedProperty 0x08274fd8
#define ADDR_MainMediaMenu_InvalidateLibraryBrowserCache 0x08224a9c
#define ADDR_MainMediaMenu_ConfigureLibraryBrowser 0x08223ab8
#define ADDR_MainMediaMenu_HandleSongsSelected 0x08225134
#define ADDR_MainMediaMenu_HandleArtistsSelected 0x082258f4
#define ADDR_MainMediaMenu_HandleAlbumsSelected 0x08225298
#define ADDR_MainMediaMenu_HandleGenresSelected 0x08225400
#define ADDR_MainMediaMenu_HandleComposersSelected 0x082261d8
#define ADDR_ArtistsController_SelectRow 0x0821faf8
#define ADDR_ComposersController_SelectRow 0x082288a4
#define ADDR_SongList_ViewAlbum 0x08218e00
#define ADDR_SongList_ViewArtist 0x08218f74
#define ADDR_NowPlaying_ViewAlbum 0x082138d8
#define ADDR_NowPlaying_ViewArtist 0x08213af0
#define ADDR_MainMenu_Activate 0x08226fb0
#define ADDR_MusicMenu_Activate 0x08228290
#define ADDR_AlbumsController_ApplyRequestedAlbum 0x0821b744
#define ADDR_ArtistsController_ApplyRequestedArtist 0x0821f66c
#define ADDR_Timer_IsRunning 0x081216d0
#define ADDR_Navigator_PopToMainScreenOnly 0x08289864
#define ADDR_DiskModeModel_Create 0x0814ebcc
#define ADDR_DiskModeModel_Destroy 0x0814ec50
#define ADDR_DiskModeModel_GetProperty 0x0814e934
#define ADDR_DiskModeModel_SetProgressMaximum 0x0814ea7c
#define ADDR_DiskModeModel_SetProgressValue 0x0814ea94
#define ADDR_DiskModeModel_NotifyProgress 0x0814eb54
#define ADDR_DiskModeModel_NotifySyncArrows 0x0814ead0
#define ADDR_DiskModeModel_NotifyText 0x0814eaec
#define ADDR_DiskModeModel_NoteActivity 0x0814e6c8
#define ADDR_DiskModeModel_IsBusy 0x0814eb6c
#define ADDR_DiskModeController_CreateNamed 0x0814e570
#define ADDR_DiskModeController_CreateScreen 0x0814e7d8
#define ADDR_DiskModeController_Construct 0x0814e894
#define ADDR_DiskModeController_Destroy 0x0814e8e4
#define ADDR_DiskModeController_Activate 0x0814e58c
#define ADDR_DiskModeController_Deactivate 0x0814e698
#define ADDR_DiskModeController_HandleEvent 0x0814e880
#define ADDR_DiskModeController_HandleTimer 0x0814e6f8
#define ADDR_DiskModeController_SwitchToConnected 0x0814e5c0
#define ADDR_DiskModeController_ShowConnected 0x0814e790
#define ADDR_DiskModeController_ShowDisconnected 0x0814e82c
#define ADDR_DiskModeController_ShowLoading 0x0814e6e0
#define ADDR_DiskModeController_StartSyncing 0x0814e4d0
#define ADDR_DiskModeController_ShouldSync 0x0814e470
#define ADDR_DiskModeController_HandleActivity 0x0814e844
#define ADDR_DiskModeController_HandleBusyActivity 0x0814e860
#define ADDR_ScreenController_StartTimer 0x081032fc
#define ADDR_ScreenController_RestartTimer 0x08103360
#define ADDR_ScreenController_StopTimer 0x081032b8
#define ADDR_ResourceScreen_SwitchLayout 0x08398a70
#define ADDR_CoverFlowScreen_HandleEvent 0x0839a920
#define ADDR_CoverFlowController_TransitionEnded 0x081632b4
#define ADDR_CoverFlowController_Deactivate 0x08163084
#define ADDR_LayoutManager_HandleEvent 0x0817a10c
#define ADDR_UI_FinishTransition 0x081798ec
#define ADDR_UI_RemovePendingAnimation 0x081743a0
#define ADDR_AnimationScheduler_ReapFinished 0x08163944
#define ADDR_BitmapView_SizeToBitmap 0x080fff4c
#define ADDR_BitmapView_InvalidateBitmap 0x081000bc
#define ADDR_UI_ShowInstanceView 0x08174abc
#define ADDR_UI_HideInstanceView 0x081749d0
#define ADDR_UI_StartPendingAnimations 0x081788ac
#define ADDR_UI_SlideStatusBarChildrenOut 0x081794fc
#define ADDR_ResourceScreen_ShowLayout 0x08398a94
#define ADDR_ScreenDefinition_GetOrInsertLayout 0x0813ca2c
#define ADDR_TemplateView_HandleInput 0x08123ff0
#define ADDR_TemplateView_HandleWheel 0x08123e8c
#define ADDR_TemplateView_ScrollParent 0x08123db4
#define ADDR_View_Offset 0x082656fc
#define ADDR_View_OffsetBounds 0x08263eec
#define ADDR_View_OffsetChildren 0x0814d208
#define ADDR_View_Reload 0x08264f4c
#define ADDR_View_ReloadTree 0x0814d8f4
#define ADDR_View_ScrollBy 0x0814cd44
#define ADDR_View_ScrollChildren 0x0814d40c
#define ADDR_NavigatorProperties_SetPointer 0x080f7174
#define ADDR_NavigatorProperties_GetPointer 0x080f7374
#define ADDR_OptionBarView_Construct 0x081e0d1c
#define ADDR_OptionBarView_SetSelected 0x081e0688
#define ADDR_GeniusSliderView_DrawLabel 0x08196dd4
#define ADDR_MediaArtworkProvider_Construct 0x081adb60
#define ADDR_MediaArtworkProvider_LoadShowcases 0x081ad33c
#define ADDR_MediaArtworkProvider_ApplyShowcaseBudgets 0x081ad9c4
#define ADDR_MediaArtworkProvider_ShrinkShowcases 0x081ad2d0
#define ADDR_MediaArtworkShowcaseWindow_Next 0x081ac45c
#define ADDR_MediaArtworkProvider_UnloadShowcases 0x081ad188
#define ADDR_MediaArtworkProvider_SetAlbumSource 0x081ad094
#define ADDR_MediaArtworkProvider_StopShowcases 0x081acfe8
#define ADDR_MediaArtworkProvider_CancelPaging 0x081ad15c
#define ADDR_MediaArtworkProvider_Stop 0x081ac798
#define ADDR_MediaArtworkProvider_SelectSlot 0x081ac884
#define ADDR_MediaArtworkProvider_GetShowcase 0x081ac7f8
#define ADDR_MediaArtworkProvider_PageSlot 0x081ac594
#define ADDR_MediaArtworkShowcase_HasAlbums 0x081ada48
#define ADDR_MediaArtworkShowcase_ResizeAlbums 0x083d9628
#define ADDR_MediaArtworkShowcaseWindow_Construct 0x081ac4b0
#define ADDR_MediaArtworkAlbumSource_GetSlot 0x08142804
#define ADDR_MediaArtworkAlbumSource_AddAlbum 0x08142798
#define ADDR_MediaArtworkAlbumSourceRef_Init 0x08395848
#define ADDR_MediaArtworkAlbumSourceRef_Get 0x083ccd2c
#define ADDR_MediaArtworkAlbumSourceRef_Assign 0x083958b0
#define ADDR_MediaArtworkAlbumSourceRef_Release 0x0839387c
#define ADDR_AlarmsService_Get 0x080ff998
#define ADDR_AlarmsService_SelectSleepTimer 0x080fdf5c
#define ADDR_ScreenLockService_Get 0x08275c10
#define ADDR_ScreenLockService_GetFocusedDigit 0x08275b98
#define ADDR_FairPlay_StorageHandle 0x089d2bd4
#define ADDR_Settings_LanguageTable 0x089d4a24
#define ADDR_FontFile_slots 0x08adfeb8
#define ADDR_FontScaler_Engine 0x089d87d4
#define ADDR_ScalableFont_vtable 0x0898baec
#define ADDR_FontCache_Instance 0x089d4f2c
#define ADDR_EventManager 0x089d38c0
#define ADDR_MediaGroupAccumulator 0x089d2bcc
#define ADDR_LibraryBrowser_vtable 0x0898ca84
#define ADDR_SearchService_vtable 0x0898c044
#define ADDR_SearchService_Instance 0x089d8694
#define ADDR_MemoryWindow 0x08a18d70
#define ADDR_ATA_DriverTable 0x089d313c
#define ADDR_Disk_Driver 0x089d3134
#define ADDR_Disk_Handle 0x089d3138
#define ADDR_LoadProgress_Instance 0x089d2c14
#define ADDR_PowerController_Instance 0x089d4e18
#define ADDR_PowerController_Transitions 0x083ed4ec
#define ADDR_PowerController_StateHandlers 0x083ed3bc
#define ADDR_BankResourceService_vtable 0x08992a88
#define ADDR_LanguageBankImages 0x08833a00
#define ADDR_LanguageBanks_Instance 0x089d87e0
#define ADDR_LanguageResourceService_vtable 0x0898ba50
#define ADDR_FileVolumeTable_Instance 0x089d3848
#define ADDR_TimeZoneOffsets 0x083eb8ec
#define ADDR_EULimitConfirmation_vtable 0x089a89c0
#define ADDR_EULimitConfirmationScreen_vtable 0x089a47dc
#define ADDR_SongText_CompareOptions 0x089d37fc
#define ADDR_SilverGlobalController_Events 0x08419d9c
#define ADDR_DiskModeController_Instance 0x089d4dec
#define ADDR_DiskModeModel_Instance 0x089d4df4
#define ADDR_DiskModeController_vtable 0x0898ed9c
#define ADDR_DiskModeScreenController_vtable 0x0899e154
#define ADDR_DiskModeModel_vtable 0x0898eec8
#define ADDR_ResourceScreenController_vtable 0x0899d3fc
#define ADDR_BitmapView_vtable 0x08988900
#define ADDR_SleepTimerChoices 0x089d3980
#define ADDR_SettingsMenuListScreenController_vtable 0x089a3ae0
#define ADDR_ExtrasMenuScreenController_vtable 0x0899cb30
#define ADDR_GamesMenuScreenController_vtable 0x0899c798
#define ADDR_ArtistsScreenController_vtable 0x089a40e4
#define ADDR_AlbumsScreenController_vtable 0x089a3514
#define ADDR_NestedPlaylistsScreenController_vtable 0x089a6380
#define ADDR_NestedVideoPlaylistsScreenController_vtable 0x089a6bfc
#define ADDR_ITunesUEpisodesScreenController_vtable 0x089a67ec
#define ADDR_AudiobooksScreenController_vtable 0x089a59d4
#define ADDR_MoviesScreenController_vtable 0x089a3980
#define ADDR_TVEpisodesScreenController_vtable 0x089a5b4c
#define ADDR_TextMenuRow_vtable 0x0899b904
#define ADDR_SelectionBar_RamGradientStart 0x089d4ee8
#define ADDR_SelectionBar_RamGradientEnd 0x089d4eec
#define ADDR_MediaArtworkShowcaseAlbumsPerBlock 0x083ecfb0
#define ADDR_MediaArtworkShowcaseAlbumLimit 0x083ecfc0
#define ADDR_Kernel_GetCurrentTask 0x22003ed0
#define ADDR_Kernel_SetPriority 0x22003bec
#define ADDR_MeCCATrackLoader_PlayIndex 0x0822c950
#define ADDR_MediaParserFactory_Create 0x08200064
#define ADDR_PCMDecoder_ScheduleNext 0x081a56a4
#define ADDR_PCMDecoder_WaitForWork 0x081a56c8
#define ADDR_Semaphore_Post 0x0804b8fc
#define ADDR_StreamEngine_OpenStream 0x081be33c
#define ADDR_TrackLoader_StartStream 0x081f7774
#define ADDR_MeCCA_DecoderSlotRef 0x22008d64
#define ADDR_MeCCA_EndOfStreamSemaphore 0x22008d70
#define SITE_DisplayPipe_SetBackgroundColor_slot 0x0898e590
#define SITE_PowerStatusView_Draw_slot 0x08992994
#define SITE_PowerStatusView_FitChildren_slot 0x089929a8
#define SITE_PowerStatusView_OnNotify_slot 0x089929f8
#define SITE_GameInput_ReadWheel_entry 0x082bda94
#define SITE_UI_PreloadScreenGlyphs_BuildPermanent_call 0x081af3d0
#define SITE_UI_PreloadScreenGlyphs_BuildNormal_call 0x081af48c
#define SITE_InputWheel_ConsumeMotionAndExtra_entry 0x080d1a78
#define SITE_MediaListSelection_IndexedProperty_slot 0x08990cdc
#define SITE_NowPlayingModel_Property_slot 0x08998708
#define SITE_MediaListSelection_Destroy_slot 0x08990c5c
#define SITE_MediaListSelection_Destroy_call 0x0816d4fc
#define SITE_ITunesDB_DiscardMhod_call 0x0808b194
#define SITE_ITunesDB_SkipMhod_call 0x0808b1ac
#define SITE_ITunesDB_ImportPlaylistOrderIndex_call 0x0808a36c
#define SITE_MediaPlayer_PlayBrowserSelection_CreatePlaybackList_call 0x08170ce8
#define SITE_MediaPlayer_RebuildPlaybackListFromBrowser_CreatePlaybackList_call        \
#define SITE_MediaBrowser_CopyMatchingEntries_CopyEntryAtPosition_call 0x0803c0c4
#define SITE_MediaBrowser_CopyMatchingEntries_ReleaseStringCaches_branch 0x0803c104
#define SITE_MediaList_CopyEntryTree_LinkEntryAfterCursor_call 0x080c6b58
#define SITE_MediaList_CopyEntryTree_Notifier_Post_call 0x080c6be0
#define SITE_MediaList_Destroy_entry 0x0803e300
#define SITE_SearchService_Prepare_entry 0x08128124
#define SITE_SearchService_Prepare_Create_call 0x08129288
#define SITE_SearchService_Prepare_ModulePrepare_branch 0x080f8ec8
#define SITE_SearchService_Prepare_ModuleReload_call 0x080f8e0c
#define SITE_SearchController_Deactivate_entry 0x08125d20
#define SITE_MediaBrowser_SelectListIndex_entry 0x0805b8a0
#define SITE_MediaList_AddRecordEntry_LinkEntryAfterCursor_call 0x080311dc
#define SITE_MediaList_AddRecordEntry_Notifier_Post_call 0x080311f8
#define SITE_ITunesDB_ImportPlaylistDataset_call 0x08058f58
#define SITE_MediaBrowser_AccumulateArtistGroup_CompareArtist_call 0x080c6cb8
#define SITE_MediaBrowser_AccumulateArtistGroup_CompareAlbum_call 0x080c6dc8
#define SITE_MediaList_PostAdded_call 0x0808a424
#define SITE_LibraryBrowser_Reset_SelectListIndex_branch 0x08131384
#define SITE_SearchService_ResetBrowser_Create_call 0x08129280
#define SITE_SearchService_ResetBrowser_Prepare_call 0x08128178
#define SITE_MediaBrowser_BuildGroupedValues_CompareUtf16_call 0x080823dc
#define SITE_SearchController_Activate_ResetBrowser_call 0x08125c24
#define SITE_SearchController_AddRowToOnTheGo_ResetBrowser_call 0x08126690
#define SITE_SearchController_PlayRow_ResetBrowser_call 0x0812679c
#define SITE_PlayCounts_Write_SaveAll_call 0x080638f4
#define SITE_PlayCounts_Write_PrepareDiskMode_call 0x0805dff0
#define SITE_PlayCounts_Read_call 0x0805dd88
#define SITE_ITunesDB_JumpIndexBytesLimit_word 0x0808a30c
#define SITE_ITunesDB_OrderIndexBytesLimit_word 0x0808a354
#define SITE_ITunesDB_ReadImportBytesLimit_word 0x08068fdc
#define SITE_ITunesDB_SeriesName_EnsureExtension_call 0x0808b12c
#define SITE_ITunesDB_EpisodeNumber_EnsureExtension_call 0x0808b150
#define SITE_MediaBrowser_ClearArtists_entry 0x0804e850
#define SITE_MediaBrowser_BuildAlbums_RefreshCounts_call 0x08106814
#define SITE_MediaBrowser_BuildAlbums_SecondaryInit_call 0x08133bb4
#define SITE_LibraryBrowser_BuildAlbums_slot 0x0898cb94
#define SITE_LibraryBrowser_BuildSongs_slot 0x0898cb8c
#define SITE_LibraryBrowser_BuildSongs_CountSongs_branch 0x08130e40
#define SITE_MediaBrowser_BuildGroupedValues_Genres_call 0x080492a0
#define SITE_MediaBrowser_BuildGroupedValues_Composers_call 0x080490cc
#define SITE_MediaBrowser_BuildSongs_GetOrderMode_call 0x0807b8d4
#define SITE_MediaPlayer_PlayBrowserSelection_GetOrderMode_call 0x08170d0c
#define SITE_MediaPlayer_PlayBrowserSelection_GetOrderModeSingle_call 0x08170d48
#define SITE_MediaPlayer_RebuildPlaybackListFromBrowser_GetOrderMode_call 0x0816f3d4
#define SITE_MediaBrowser_BuildSongs_OrderFlag_word 0x0807b8e0
#define SITE_MediaBrowser_CountSongs_BuildSongs_call 0x080493f0
#define SITE_MediaBrowser_FindSongRowByDbid_BuildSongs_call 0x0804a060
#define SITE_OnTheGo_AddSelection_BuildSongs_call 0x0807c868
#define SITE_OnTheGo_AddSelection_GetOrderMode_call 0x0807c7dc
#define SITE_OnTheGo_AddSelection_GetOrderModeAll_call 0x0807c89c
#define SITE_OnTheGo_AddSelection_GetOrderModeAllPlayer_call 0x0807c8e0
#define SITE_OnTheGo_AddBrowserSelection_AddToOnTheGo_call 0x0810960c
#define SITE_MediaPlayer_PlayBrowserSelection_GetOrderFlag_call 0x08170d00
#define SITE_MediaPlayer_PlayBrowserSelection_GetOrderFlagSingle_call 0x08170d3c
#define SITE_MediaPlayer_RebuildPlaybackListFromBrowser_GetOrderFlag_call 0x0816f3c8
#define SITE_MediaBrowser_ReadSongJumpLabel_entry 0x0804860c
#define SITE_LibraryBrowser_CopySongJumpLabel_ReadSongJumpLabel_call 0x08132dc0
#define SITE_MediaBrowser_BuildCompilationAlbums_RefreshCounts_call 0x08106840
#define SITE_MediaBrowser_BuildCompilationAlbums_Merged_call 0x08049188
#define SITE_MediaBrowser_ReadAlbumJumpLabel_entry 0x08047aa0
#define SITE_MediaBrowser_BuildArtists_RefreshCounts_call 0x08106808
#define SITE_MediaBrowser_BuildArtists_SecondaryInit_call 0x08133bac
#define SITE_LibraryBrowser_BuildArtists_slot 0x0898cb90
#define SITE_ArtistGroup_literal 0x08049020
#define SITE_FixedPool_Allocate_entry 0x08052f6c
#define SITE_FixedPool_Free_entry 0x0803dfdc
#define SITE_FixedPool_FreeChunk_entry 0x080cd91c
#define SITE_FixedPool_Destroy_entry 0x0803e06c
#define SITE_HeapBuffer_Resize_entry 0x080523c0
#define SITE_HeapBuffer_Grow_entry 0x08052334
#define SITE_HeapBuffer_Grow_Resize_call 0x0805237c
#define SITE_Hibernate_MmuSetup_call 0x080d25a0
#define SITE_Hibernate_MemoryWindowRestore_call 0x080d25a4
#define SITE_System_PrepareDiskMode_ReleaseVolumes_call 0x0805e188
#define SITE_System_PrepareDiskMode_FontCacheCloseAll_call 0x0805e180
#define SITE_MusicLoadingTask_Run_StartGlyphPreload_call 0x081aec38
#define SITE_App_PollMusicLoading_GlyphsReady_call 0x0810a52c
#define SITE_App_ShowDiskModeScreen_call 0x0810b788
#define SITE_DiskModeController_ShowLoading_call 0x08107f00
#define SITE_DiskModeController_ShowDisconnected_call 0x08108c04
#define SITE_DiskModeModel_NotifyProgress_PollMusicLoading_branch 0x0810a564
#define SITE_System_SaveAll_PlaybackEvent_call 0x08172988
#define SITE_System_SaveAll_ExitDiskMode_call 0x0810b684
#define SITE_System_SaveAll_PrepareDiskMode_call 0x0805e000
#define SITE_DiskMode_ClientsAllowRequest_call 0x0810b740
#define SITE_DiskMode_ClientsAllowEntry_call 0x08108a00
#define SITE_System_PrepareDiskMode_TrackDataDestroy_call 0x0805e0e0
#define SITE_System_PrepareDiskMode_TrackDataCreate_call 0x0805e0f8
#define SITE_SilverGlobalController_MikeyCenterDoubleClick_HandleNext_call 0x081c6334
#define SITE_SilverGlobalController_MikeyCenterTripleClick_HandlePrevious_call 0x081c6364
#define SITE_FileVolume_DrainAndFlush_Retry_branch 0x0828dce4
#define SITE_Heap_FreeWithTag_entry 0x080dcb50
#define SITE_EULimitConfirmation_ApplyChoice_call 0x08223380
#define SITE_Settings_HandleLanguage_SetLanguage_call 0x0821e380
#define SITE_SettingsModel_SetLanguage_Stored_call 0x081e22c0
#define SITE_SettingsModel_ApplyLanguage_Stored_call 0x081e3928
#define SITE_SettingsModel_GetLanguageName_call 0x081e32c8
#define SITE_SettingsModel_GetPackedLanguageCode_entry 0x081e3b4c
#define SITE_SettingsModel_LanguageCount_word 0x081e1d9c
#define SITE_SettingsModel_SetLanguage_entry 0x081e226c
#define SITE_LanguageResourceService_GetResource_slot 0x0898bab4
#define SITE_DiskModeModel_GetProperty_slot 0x0898ef2c
#define SITE_DiskModeController_HandleTimer_slot 0x0898ee7c
#define SITE_DiskModeScreenController_HandleTimer_slot 0x0899e234
#define SITE_MenuItem_SetVisible_branch 0x0827e3a8
#define SITE_ProgressBar_Draw_slot 0x0899a450
#define SITE_ProgressBarStyle8_Draw_slot 0x0899abf8
#define SITE_MarqueeTextView_SetText_GetUtf8_call 0x081a8ac8
#define SITE_MarqueeTextView_Draw_slot 0x0899361c
#define SITE_MarqueeTextView_Draw_CopyVisibleRect_call 0x081a8f38
#define SITE_MarqueeTextView_Draw_CopyWrappedRect_call 0x081a8f98
#define SITE_ScalableFont_GetGlyphIndex_slot 0x0898baf4
#define SITE_ScalableFont_GetGlyphMetrics_slot 0x0898baf8
#define SITE_ScalableFont_RenderGlyph_slot 0x0898bb28
#define SITE_NavigatorAction_PopToScreen_call 0x08129bc4
#define SITE_CoverFlowModel_SelectAlbum_BuildMergedAlbums_call 0x08274edc
#define SITE_QuickScrollModel_AddGlyphs_slot 0x0898f210
#define SITE_QuickScrollModel_AddGlyphs_Derived_slot 0x0898f2bc
#define SITE_QuickScrollList_StepGroup_ClassifyStart_call 0x0827cc38
#define SITE_QuickScrollList_StepGroup_ClassifyBack_call 0x0827cca0
#define SITE_QuickScrollList_StepGroup_ClassifyBackKey_call 0x0827ccb8
#define SITE_QuickScrollList_StepGroup_ClassifyProbe_call 0x0827ccfc
#define SITE_QuickScrollList_StepGroup_ClassifyWalk_call 0x0827cd68
#define SITE_QuickScrollList_Update_ClassifyLabel_call 0x0827e474
#define SITE_QuickScrollList_Update_ShowDigitsImage_call 0x0827e4a0
#define SITE_QuickScrollList_Update_SetText_call 0x0827e4f0
#define SITE_GeniusSliderView_DrawColor_call 0x08196e24
#define SITE_SelectionBar_TopLine_literal 0x08263e10
#define SITE_MediaArtworkProvider_LoadShowcases_entry 0x081ad33c
#define SITE_MediaArtworkProvider_LoadShowcases_ExitDiskMode_call 0x0810b5ec
#define SITE_ATA_Open_WaitNotBusy_call 0x08362e00
#define SITE_ATA_DriverTable_ReadSectors_slot 0x089d3148
#define SITE_ATA_DriverTable_WriteSectors_slot 0x089d314c
#define SITE_ScsiDiskMedia_HandlePowerEvent_InitAndOpen_branch 0x08130c0c
#define SITE_MeCCATrackLoader_PlayIndex_slot 0x089aa490
#define ATADrive_registers 0x3c
#define ATADrive_open 0x44
#define ATARegisters_status 0x1c
#define ArtworkDatabase_thumb_count 0x24
#define ArtworkDatabase_thumb_pool 0x30
#define DisplayPipe_background_color 0x24
#define GameLanguage_preference 0x0
#define GameLanguage_locale 0x4
#define GameLanguage_bytes 0x8
#define SettingsLanguage_name 0x0
#define SettingsLanguage_code 0x4
#define SettingsLanguage_preference 0x8
#define SettingsLanguage_bytes 0xc
#define Font_glyph_set_method 0x28
#define Font_uses_glyph_set_method 0x14
#define Font_build_glyphs_method 0x1c
#define Font_open_method 0x2c
#define Font_close_method 0x30
#define Font_glyph_index_method 0x8
#define Font_glyph_metrics_method 0xc
#define Font_built_glyph_method 0x20
#define Font_render_glyph_method 0x3c
#define Font_style 0x4c
#define Font_ascent 0x52
#define Font_descent 0x54
#define ScalableFont_file_slot 0x64
#define ScalableFont_size 0x68
#define ScalableFont_char_width 0x7c
#define ScalableFont_char_height 0x80
#define ScalableFont_hres 0x84
#define ScalableFont_vres 0x88
#define FT_Size_x_ppem 0xc
#define FT_Size_y_ppem 0xe
#define FT_Renderer_raster 0x3c
#define FT_Renderer_raster_render 0x40
#define FT_Raster_Params_target 0x0
#define FT_Raster_Params_source 0x4
#define FT_Raster_Params_flags 0x8
#define FT_Raster_Params_bytes 0x30
#define FT_Outline_n_contours 0x0
#define FT_Outline_n_points 0x2
#define FT_Outline_points 0x4
#define FT_Outline_tags 0x8
#define FT_Outline_contours 0xc
#define FT_Outline_flags 0x10
#define FT_Outline_bytes 0x14
#define FT_Bitmap_rows 0x0
#define FT_Bitmap_width 0x4
#define FT_Bitmap_pitch 0x8
#define FT_Bitmap_buffer 0xc
#define FT_Bitmap_bytes 0x18
#define GlyphMetrics_width 0x4
#define GlyphMetrics_height 0x8
#define GlyphMetrics_advance 0xc
#define GlyphMetrics_left 0xe
#define GlyphMetrics_top 0x12
#define GlyphMetrics_bytes 0x14
#define BitSet_capacity 0x0
#define BitSet_count 0x4
#define BitSet_bits 0x8
#define EventManager_events 0x8
#define EventManager_handler_capacity 0xc
#define EventManager_handler_count 0x10
#define EventManager_handlers 0x14
#define EventManager_queue 0x18
#define EventManager_free_events 0x1c
#define EventManager_free_events_tail 0x20
#define EventManager_free_lock 0x24
#define EventManagerEvent_next 0x0
#define EventManagerEvent_message 0x4
#define EventManagerEvent_bytes 0x20
#define SearchService_library_browser 0x28
#define SearchService_query_active 0x19
#define SearchService_kind_mode 0x1a
#define SearchService_results 0x2c
#define SearchService_empty_results 0x30
#define SearchService_rows 0x4c
#define SearchService_request 0x64
#define SearchService_busy 0x6c
#define MediaBrowser_list_receiver 0xf04
#define MediaBrowser_voice_memos 0xf50
#define MediaBrowser_game_audio_files 0xf5c
#define MediaBrowser_genius_mixes 0xf74
#define MediaBrowser_genius_mix_count 0xf78
#define MediaBrowser_library_charset 0xfa0
#define MediaBrowser_audiobooks 0xf58
#define MediaBrowser_filtered_playlists 0xf6c
#define MediaBrowser_filtered_playlist_count 0xf70
#define MediaBrowser_podcast_group_filter 0x82c
#define MediaBrowser_kind22_group_filter 0xa2c
#define MediaBrowser_series_name_filter 0xc2c
#define MediaBrowser_season_filter 0xe2c
#define MediaBrowser_podcast_rows 0xebc
#define MediaBrowser_podcast_rows_end 0xec0
#define MediaBrowser_podcast_rows_capacity 0xec4
#define MediaBrowser_kind22_rows 0xec8
#define MediaBrowser_kind22_rows_end 0xecc
#define MediaBrowser_kind22_rows_capacity 0xed0
#define MediaBrowser_artists_end 0xe68
#define MediaBrowser_artists_capacity 0xe6c
#define MediaBrowser_albums_capacity 0xeb8
#define MediaBrowser_genre_tokens 0xe40
#define MediaBrowser_genre_jump 0xe44
#define MediaBrowser_genre_count 0xe48
#define MediaBrowser_composer_tokens 0xe70
#define MediaBrowser_composer_jump 0xe74
#define MediaBrowser_composer_count 0xe78
#define MediaBrowser_compilation_albums 0xef9
#define MediaBrowser_exclude_compilations 0xefa
#define MediaBrowser_registry_slot 0x1
#define MediaBrowser_list 0x4
#define MediaBrowser_list_index 0x8
#define MediaBrowser_selected_genre 0xc
#define MediaBrowser_selected_composer 0x14
#define MediaBrowser_genre_filter 0x2c
#define MediaBrowser_artist_filter 0x22c
#define MediaBrowser_composer_filter 0x42c
#define MediaBrowser_album_filter 0x62c
#define MediaBrowser_include_kinds 0xe30
#define MediaBrowser_exclude_kinds 0xe34
#define MediaBrowser_songs 0xeec
#define MediaBrowser_song_jump 0xef0
#define MediaBrowser_song_count 0xef4
#define LibraryBrowser_delete_method 0x1c
#define LibraryBrowser_select_value_method 0x44
#define LibraryBrowser_kind_masks_method 0x5c
#define LibraryBrowser_artist_sort_method 0xd8
#define LibraryBrowser_order_selector_3_method 0xdc
#define LibraryBrowser_order_selector_0_method 0xe0
#define LibraryBrowser_order_selector_2_method 0xe4
#define LibraryBrowser_order_selector_9_method 0xe8
#define LibraryBrowser_order_selector_4_method 0xec
#define LibraryBrowser_order_selector_5_method 0xf0
#define LibraryBrowser_order_selector_8_method 0xf4
#define LibraryBrowser_order_selector_7_method 0xf8
#define LibraryBrowser_order_selector_6_method 0xfc
#define LibraryBrowser_select_artist_method 0x40
#define LibraryBrowser_select_genre_method 0x48
#define LibraryBrowser_select_composer_method 0x4c
#define LibraryBrowser_build_songs_method 0x108
#define LibraryBrowser_build_genres_method 0x114
#define LibraryBrowser_build_composers_method 0x118
#define LibraryBrowser_order_flag_method 0x100
#define LibraryBrowser_build_artists_method 0x10c
#define LibraryBrowser_build_albums_method 0x110
#define LibraryBrowser_album_value_method 0x13c
#define LibraryBrowser_album_name_method 0x16c
#define LibraryBrowser_album_subtitle_method 0x170
#define LibraryBrowser_album_artwork_method 0x234
#define LibraryBrowser_jump_label_method 0x24c
#define LibraryBrowser_song_jump_label_method 0x240
#define LibraryBrowser_item_flags 0x44
#define AlbumArtworkProvider_selector 0x4
#define AlbumArtworkProvider_source_kind 0x8
#define AlbumArtworkProvider_artwork_model 0x10
#define AlbumArtworkProvider_bytes 0x1c
#define LibraryModelRefBlock_model 0x0
#define LibraryModelRefBlock_count 0x4
#define LibraryModelRefBlock_lock 0x8
#define LibraryModelRefBlock_bytes 0xc
#define ArtistGroup_token 0x0
#define ArtistGroup_display_token 0x4
#define ArtistGroup_artwork 0x8
#define ArtistGroup_artwork_count 0xc
#define ArtistGroup_albums 0x10
#define ArtistGroup_bytes 0x14
#define MediaGroupAccumulator_compilation 0x0
#define MediaGroupAccumulator_various_artists 0xc
#define MediaGroupAccumulator_row 0x14
#define MediaGroupAccumulator_album 0x18
#define MediaGroupAccumulator_artist 0x1c
#define MediaJumpIndex_count 0x0
#define MediaJumpIndex_entries 0x4
#define MediaJumpEntry_label 0x0
#define MediaJumpEntry_first_index 0x4
#define MediaJumpEntry_bytes 0x8
#define MediaEntry_group_id 0x14
#define MediaEntry_source_id 0x18
#define MediaList_entry_pool 0x3c
#define MediaList_entry_order_index 0x224
#define MediaList_kind_flags 0x1ac
#define MediaList_media_kinds 0x1a8
#define MediaList_match_cache_slots 0x1ad
#define MediaList_order_position_map 0x470
#define MediaList_kind_counts_dirty 0x618
#define MediaList_video_track_count 0x61c
#define MediaList_music_track_count 0x620
#define MediaList_notifier 0x48
#define MediaList_receiver 0x7c
#define MediaList_kind 0x198
#define MediaListSelection_model 0x18
#define ArtworkSession_worker 0x14
#define MediaRecord_id 0x18
#define MediaRecord_flags_1c 0x1c
#define MediaRecord_previous 0x8
#define MediaRecord_extension 0x10
#define MediaRecord_track_id 0x20
#define MediaRecord_title 0x28
#define MediaRecord_artist 0x2c
#define MediaRecord_display_artist 0x30
#define MediaRecord_album 0x34
#define MediaRecord_grouping 0x38
#define MediaRecord_composer 0x3c
#define MediaRecord_genre 0x40
#define MediaRecord_kind 0x44
#define MediaRecord_eq 0x48
#define MediaRecord_comment 0x4c
#define MediaRecord_category 0x50
#define MediaRecord_length_ms 0x5c
#define MediaRecord_bookmark_ms 0x68
#define MediaRecord_year 0x7a
#define MediaRecord_rating 0x7e
#define MediaRecord_play_count 0x90
#define MediaRecord_play_count_2 0x94
#define MediaRecord_play_count_synced 0x9c
#define MediaRecord_skip_count_synced 0xac
#define MediaRecord_skip_count 0xa0
#define MediaRecord_skip_count_2 0xa4
#define MediaRecord_artwork_id 0xf0
#define MediaRecord_path 0xc0
#define MediaRecord_dbid 0x110
#define MediaRecord_genius_id 0x118
#define SongRecordExtension_flags 0x0
#define SongRecordExtension_podcast_url 0x4
#define SongRecordExtension_description 0x8
#define SongRecordExtension_series_name 0xc
#define SongRecordExtension_episode_number 0x10
#define SongRecordExtension_release_date 0x18
#define SongRecordExtension_bytes 0x2c
#define MediaPlayer_play_state 0x93d
#define MediaPlayer_rebuild_from_browser_method 0x134
#define NowPlayingModel_idle_timer 0xc0
#define TrackData_record_count 0x24
#define TrackData_records 0x28
#define TrackData_records_tail 0x2c
#define TrackData_flags_20 0x20
#define TrackData_flags_21 0x21
#define TrackData_record_pool 0x44
#define TrackData_extension_pool 0x48
#define TrackData_notifier 0x54
#define TrackData_receiver 0x88
#define TrackData_title_cache 0xc0
#define TrackData_display_artist_cache 0x170
#define TrackData_album_cache 0x1c8
#define TrackData_grouping_cache 0x220
#define TrackData_genre_cache 0x278
#define TrackData_kind_cache 0x2d0
#define TrackData_eq_cache 0x328
#define TrackData_comment_cache 0x380
#define TrackData_category_cache 0x3d8
#define TrackData_location_caches 0x430
#define TrackData_description_cache 0x7a0
#define TrackData_podcast_url_cache 0x7f8
#define TrackData_series_name_cache 0x850
#define TrackData_episode_number_cache 0x8a8
#define TrackData_record_index 0x900
#define TrackData_default_extension 0x918
#define TrackData_genius_playlist_size 0x90c
#define TrackData_genius_playlist_min 0x90e
#define MediaListSelection_model 0x18
#define MediaListSelection_all_row 0x25
#define MediaListSelection_status_icon 0x258
#define MediaListSelection_selected_status_icon 0x310
#define Genius_builder 0x2c
#define Genius_enabled 0x34
#define Genius_playlist_size 0x36
#define Genius_playlist_min 0x38
#define HeapBuffer_data 0x0
#define HeapBuffer_magic 0x4
#define HeapBuffer_capacity 0x8
#define HeapBuffer_length 0xc
#define MemoryWindow_enabled 0x0
#define MemoryWindow_virtual_base 0x4
#define MemoryWindow_physical_base 0x8
#define MemoryWindow_bytes 0xc
#define App_music_loading_timer 0x82c
#define App_sleep_timer_remaining 0x49c
#define App_disk_mode_flag 0x8c8
#define App_disk_mode_state 0x8c9
#define Array_count 0x4
#define Array_get_method 0x3c
#define PowerController_awake 0x6a
#define PowerController_claims_wheel_events 0xcc
#define PowerController_skips_wheel_decode 0xcd
#define PowerController_sleep_after_wake 0xc4
#define LoadProgress_stage 0x0
#define LoadProgress_stage_value 0x4
#define LoadProgress_stage_base 0x8
#define LoadProgress_total 0xc
#define LoadProgress_weights 0x10
#define LoadProgress_bytes 0x2c
#define ResourceBank_bytes 0x1c
#define BankResourceService_banks 0x18
#define BankResourceService_selected_code 0x40
#define BankResourceService_selected_bank 0x44
#define BankResourceService_get_resource_method 0x64
#define BankResourceService_set_resource_method 0x68
#define BankResourceService_select_method 0x74
#define BankResourceService_register_method 0x7c
#define LanguageBanks_banks 0x10
#define LanguageBanks_bytes 0x30
#define LanguageResourceService_date_strings 0x48
#define LocaleDateTime_month_names 0x0
#define LocaleDateTime_short_month_names 0x180
#define LocaleDateTime_weekday_names 0x1f8
#define LocaleDateTime_short_weekday_names 0x2d8
#define LocaleDateTime_am 0x31e
#define LocaleDateTime_pm 0x326
#define LocaleDateTime_ampm_width 0x32e
#define LocaleDateTime_bytes 0x480
#define LocaleDateTimeResource_month_names 0x0
#define LocaleDateTimeResource_short_month_names 0x30
#define LocaleDateTimeResource_weekday_names 0x60
#define LocaleDateTimeResource_short_weekday_names 0x7c
#define LocaleDateTimeResource_am 0x98
#define LocaleDateTimeResource_pm 0x9c
#define LocaleDateTimeResource_bytes 0x108
#define ScaledFontEntry_size 0x88
#define ScaledFontEntry_font 0x98
#define PreferencesFile_language_index 0xafc
#define PreferencesFile_preference_60bc 0xb4c
#define PreferencesFile_eu_volume_limit 0xb90
#define PreferencesFile_library_loaded 0x3
#define PreferencesFile_on_the_go_dirty 0xb96
#define PreferencesFile_play_counts_dirty 0xb95
#define TimeZone_city_name 0x4
#define TimeZone_region 0x8
#define TimeZone_map_x 0xc
#define TimeZone_map_y 0xe
#define TimeZone_offset_key 0x10
#define TimeZoneOffset_minutes 0x0
#define TimeZoneOffset_key 0x2
#define TimeZoneOffset_bytes 0x4
#define StringCache_magic 0x0
#define StringCache_flags 0x4
#define StringCache_entries 0x8
#define StringCache_ref_counts 0xc
#define StringCache_data 0x10
#define StringCache_hash_index 0x14
#define StringCache_hash_index_2 0x18
#define StringCache_entry_count 0x1c
#define StringCache_free_entry 0x20
#define StringCache_free_bytes 0x24
#define StringCache_data_step 0x28
#define StringCache_entry_step 0x2c
#define StringCache_readers 0x30
#define StringCache_released_bytes 0x34
#define StringCache_name 0x38
#define StringCache_bytes 0x58
#define ScreenController_timer 0x50
#define ScreenController_timer_period 0x54
#define ScreenController_timer_method 0xe0
#define ScreenController_transition_ended_method 0x108
#define ResourceScreenController_show_layout_method 0x124
#define ResourceScreenController_vtable_bytes 0x128
#define AlarmsService_sleep_timer_choice 0x48
#define AlarmsService_sleep_timer_choices 0x90
#define AlarmsService_sleep_timer_choice_count 0x94
#define SleepTimerChoice_label 0x0
#define SleepTimerChoice_minutes 0x4
#define SleepTimerChoice_bytes 0x8
#define ProgressBar_value 0xa8
#define ProgressBar_thumb_resource 0xc0
#define ProgressBar_thumb_cache 0xc4
#define ProgressBar_empty_left_resource 0xc8
#define ProgressBar_empty_left_cache 0xcc
#define ProgressBar_empty_right_resource 0xd0
#define ProgressBar_empty_right_cache 0xd4
#define ProgressBar_empty_middle_resource 0xd8
#define ProgressBar_empty_middle_cache 0xdc
#define ProgressBar_fill_left_resource 0xe0
#define ProgressBar_fill_left_cache 0xe4
#define ProgressBar_fill_right_resource 0xe8
#define ProgressBar_fill_right_cache 0xec
#define ProgressBar_fill_middle_resource 0xf0
#define ProgressBar_fill_middle_cache 0xf4
#define ProgressBar_alternate_left_resource 0xf8
#define ProgressBar_alternate_left_cache 0xfc
#define ProgressBar_alternate_right_resource 0x100
#define ProgressBar_alternate_right_cache 0x104
#define ProgressBar_alternate_middle_resource 0x108
#define ProgressBar_alternate_middle_cache 0x10c
#define ProgressBar_style 0x110
#define ProgressBar_timer 0x114
#define ProgressBar_flags 0x140
#define ProgressBar_descriptor_byte 0x148
#define ProgressBar_vtable_bytes 0x13c
#define View_constraints 0x50
#define View_set_bounds_method 0x68
#define View_fit_children_method 0x84
#define PtrArray_count 0x4
#define PtrArray_items 0x8
#define BatteryGauge_level 0x8
#define BitmapView_size_to_bitmap_method 0x118
#define BitmapView_load_bitmap_method 0x120
#define OptionBarView_segments 0xac
#define OptionBarView_selection_dirty 0x120
#define OptionBarView_width_total 0xd0
#define EventTimer_deadline_us 0x8
#define EventTimer_state 0x20
#define ResourceScreenController_layout 0xe0
#define ResourceScreenController_show_reason 0xe4
#define SelectionModel_scroll_view_method 0x140
#define SelectionModel_glyphs_ready 0x118
#define LayoutManager_transition_serial 0x70
#define LayoutManager_start_time 0x84
#define LayoutManager_instance_group 0xcd
#define TemplateView_scroll_step 0xe8
#define TemplateView_scrollable 0xf0
#define TemplateView_scrollable_method 0x160
#define TemplateView_scroll_parent_method 0x164
#define View_offset_method 0xd0
#define View_reload_method 0xd8
#define View_visible_property 0x98
#define View_visible_model 0x9c
#define View_scroll_by_method 0x144
#define View_scroll_children_method 0x158
#define OptionBarSegment_model 0x0
#define OptionBarSegment_string 0x4
#define OptionBarSegment_width 0x8
#define OptionBarSegment_bytes 0xc
#define MainMediaMenu_library_cache_valid 0xb1
#define MainMediaMenu_library_cache_result 0xc0
#define QuickScrollModel_row 0x18
#define QuickScrollModel_source 0x1c
#define QuickScrollModel_visible 0x24
#define QuickScrollModel_text 0x28
#define QuickScrollModel_digits_image 0x30
#define QuickScrollList_model 0xe8
#define QuickScrollList_label_id 0x1a0
#define MediaListController_created_model 0xb2
#define SongListController_screen_definition 0xd8
#define GeniusController_screen_definition 0xd8
#define NestedPlaylistsController_screen_definition 0xf0
#define ArtistsController_screen_definition 0xd4
#define AlbumsController_screen_definition 0xd8
#define NowPlayingController_screen_definition 0xec
#define TextView_text_flags 0xf0
#define TextView_align 0xe9
#define MarqueeLine_cache 0xc
#define MarqueeLine_cache_bounds 0x50
#define PodcastEpisodesController_screen_definition 0xd0
#define ITunesUEpisodesController_screen_definition 0xd0
#define AudiobooksController_screen_definition 0xd8
#define MoviesController_screen_definition 0xd4
#define TVEpisodesController_screen_definition 0xd0
#define NestedVideoPlaylistsController_screen_definition 0xf4
#define MediaArtworkProvider_lock 0x18
#define MediaArtworkProvider_state 0x20
#define MediaArtworkProvider_windows 0x24
#define MediaArtworkProvider_showcase_blocks 0x84
#define MediaArtworkProvider_showcases 0x88
#define MediaArtworkProvider_current_loaded 0xe8
#define MediaArtworkProvider_sessions_created 0xe9
#define MediaArtworkProvider_sessions_started 0xea
#define MediaArtworkProvider_advance_armed 0xeb
#define MediaArtworkProvider_current_slot 0xec
#define MediaArtworkProvider_albums_total 0xf0
#define MediaArtworkProvider_album_source 0xf4
#define MediaArtworkProvider_cover 0xf8
#define MediaArtworkProvider_page_timer 0x1c0
#define MediaArtworkProvider_pending 0x1c4
#define MediaArtworkShowcaseWindow_size 0x0
#define MediaArtworkShowcaseWindow_count 0x4
#define MediaArtworkShowcaseWindow_start 0x8
#define MediaArtworkShowcaseWindow_end 0xc
#define MediaArtworkShowcaseWindow_current 0x10
#define MediaArtworkShowcaseWindow_hidden 0x14
#define MediaArtworkShowcase_session 0x0
#define MediaArtworkShowcase_albums 0x4
#define MediaArtworkShowcase_block_budget 0x10
#define MediaArtworkShowcase_name 0x14
#define MediaArtworkShowcase_bytes 0x18
#define MediaArtworkAlbumSource_slots 0x0
#define MediaArtworkAlbumSource_bytes 0x30
#define DiskModeModel_frame 0x18
#define DiskModeModel_busy 0x1c
#define DiskModeModel_busy_time 0x20
#define DiskModeModel_progress 0x24
#define DiskModeModel_progress_value 0x24
#define DiskModeModel_progress_minimum 0x28
#define DiskModeModel_progress_maximum 0x2c
#define DiskModeModel_bytes 0x30
#define DiskModeController_active 0xb0
#define DiskModeController_syncing 0xb1
#define DiskModeController_sync_ticks 0xb4
#define DiskModeController_activity_start 0xb8
#define DiskModeController_screen_definition 0xbc
#define DiskModeController_bytes 0xf8
#define GlyphStrikeKind_Normal 0x0
#define GlyphStrikeKind_Append 0x1
#define GlyphStrikeKind_Transient 0x2
#define GlyphStrikeKind_Permanent 0x3
#define EventMessage_Wheel 0x5765656c
#define EventManager_EventCount 0x64
#define TrackData_Magic 0x74646174
#define Notify_AddListItem 0x61706c69
#define Notify_RecordChanged 0x6d747269
#define Notify_RecordBookmark 0x6d746274
#define Notify_TrackDataChanged 0x74646472
#define PlayCounts_Magic 0x7064686d
#define MediaOrderSelector_Artist 0x1
#define MediaOrderSelector_Album 0x3
#define MediaOrderSelector_Genre 0x0
#define MediaOrderSelector_Composer 0x2
#define MediaOrderSelector_Title 0x4
#define MediaOrderSelector_Database 0x5
#define MediaOrderMode_RecordId 0x3
#define MediaOrderMode_Title 0x5
#define MediaOrderMode_Album 0x6
#define MediaOrderMode_Artist 0x7
#define MediaOrderMode_Genre 0x9
#define MediaOrderMode_Year 0xf
#define MediaOrderMode_DateAdded 0x16
#define MediaOrderMode_Composer 0x18
#define MediaOrderMode_LastCached 0x30
#define MediaListFlags_Unlisted 0x80
#define MediaEntryFlags_HasVideo 0x1000
#define MediaRecordFlags1C_Deleted 0x4000
#define TrackDataFlags20_ImportingTracks 0x2
#define TrackDataFlags21_Destroying 0x2
#define MediaRecordFlags15_Compilation 0x2
#define MediaField_Title 0x1
#define MediaField_Album 0x2
#define MediaField_Artist 0x4
#define MediaField_Year 0x20
#define MediaField_Genre 0x40
#define MediaField_DateAdded 0x2000000
#define MediaField_Composer 0x4000000
#define MediaField_DisplayArtist 0x8000000
#define MediaField_Compilation 0x80000000
#define MediaRecordFlags8F_PlaceholderAlbum 0x80
#define AlbumGroupFlags_Compilation 0x1
#define AlbumGroupFlags_PlaceholderAlbum 0x2
#define LibraryBrowserOwnership_Main 0x0
#define LibraryBrowserOwnership_Secondary 0x1
#define LibraryBrowserOwnership_Child 0x2
#define LibraryBrowserOwnership_Borrowed 0x3
#define ArtworkSource_SelectorKind 0x2
#define AlbumArtwork_Selector 0x2711
#define ArtworkCategory_Albums 0x3
#define MediaListKindFlags_Podcasts 0x10
#define MediaListKindFlags_Kind22 0x20
#define MediaListKindFlags_GeniusMix 0x40
#define FixedPool_Magic 0x46697841
#define FixedPoolChunk_Magic 0x4669784c
#define FixedPoolChunk_AllocationBytes 0x24
#define HeapBuffer_Magic 0x4d656d48
#define TaskMessageClient_GlyphBuild 0x21
#define HibernateHeader_Magic 0x68696265
#define DiskModeState_Idle 0x2a
#define DiskModeState_Requested 0x2b
#define DiskModeState_Waiting 0x2c
#define DiskModeState_Entering 0x2d
#define DiskModeState_Active 0x2e
#define DiskModeState_Reloading 0x2f
#define PowerEvent_Sleep 0xf
#define PowerEvent_SleepAgain 0x12
#define PowerState_IdleSleep 0xb
#define PowerState_RequestedSleep 0xc
#define AppMessage_DiskActivity 0x63800006
#define AppMessage_DiskBusyActivity 0x63800007
#define Resource_FONT 0x464f4e54
#define Resource_StQN 0x5374514e
#define LanguageBankImages_bytes 0xcc8f0
#define Lock_bytes 0x8
#define Mutex_bytes 0x1c
#define Preference_60BC 0x60bc
#define TimeZoneOffset_Count 0x20
#define TimeZoneRegion_Africa 0x1
#define TimeZoneRegion_Asia 0x2
#define TimeZoneRegion_Australia 0x3
#define TimeZoneRegion_Atlantic 0x4
#define TimeZoneRegion_Europe 0x5
#define TimeZoneRegion_NorthAmerica 0x6
#define TimeZoneRegion_Pacific 0x7
#define TimeZoneRegion_SouthAmerica 0x8
#define StringCacheFlags_Counted 0x1
#define StringCacheFlags_HashIndex 0x4
#define StringCacheFlags_ReadOnly 0x40
#define AnchorMode_Parent 0x0
#define AnchorMode_Width 0x5
#define AnchorMode_Height 0x6
#define AnchorMode_ContentWidth 0x7
#define AnchorMode_ContentHeight 0x8
#define AnchorMode_CenterX 0x9
#define AnchorMode_CenterY 0xa
#define SleepTimerChoice_Count 0x6
#define Service_DiskMode 0x8c80
#define DiskModeProperty_Title 0x8c81
#define DiskModeProperty_Detail 0x8c82
#define DiskModeProperty_SyncArrows 0x8c83
#define DiskModeProperty_Progress 0x8ca8
#define DiskModeSyncArrow_FrameCount 0x12
#define Service_CoverFlow 0x7a00
#define Service_Search 0x7680
#define QuickScrollProperty_Visible 0x284
#define QuickScrollProperty_Text 0x285
#define QuickScrollProperty_DigitsImage 0x286
#define Interface_OptionBar 0x9080
#define OptionBarView_MaxSegments 0x3
#define InstanceStyle_InPlace 0x0
#define InstanceStyle_InPlaceAfterSlides 0x1
#define InstanceStyle_StatusBarFromAbove 0x5
#define InstanceStyle_StillLayer2 0xc
#define InstanceStyle_StillLayer1 0xd
#define ShowReason_Push 0x0
#define ShowReason_Return 0x1
#define ShowReason_Switch 0x2
#define LibraryGrouping_Songs 0x1
#define LibraryGrouping_Genres 0x6
#define LibraryGrouping_Composers 0x7
#define LibrarySort_Title 0x1
#define LibrarySort_Album 0x3
#define LibrarySort_Genre 0x4
#define LibrarySort_Composer 0x5
#define ViewFlags_SizeToContent 0x10
#define ViewFlags_LayoutPending 0x20
#define ViewFlags_CenterInParent 0x100
#define TextFlags_Engraved 0x1000
#define TextAlign_Left 0x0
#define TextAlign_Center 0x1
#define TextAlign_Right 0x2
#define Property_ShuffleImage 0x7f15
#define Property_RepeatImage 0x7f16
#define RES_SettingsMenus_EUVolume_Confirmation_Screen 0x0dad0cac
#define RES_SettingsMenus_EUVolume_Confirmation_Screen_Default 0x0dad0cad
#define RES_SettingsMenus_DialogNotice_EULimitConfirmation_Layout 0x0dad0c46
#define RES_SettingsMenus_VolumeLimitEU_Screen_Default 0x0dad0cab
#define RES_DialogNotice_View 0x0dad0c43
#define RES_DialogNotice_DetailView 0x0dad0c44
#define RES_DialogNotice_SettingsOptions 0x0dad0c45
#define RES_SettingsMenus_DialogNotice_Template 0x0dad02a3
#define RES_EUVolumeDialog_Main_Source 0x0000072c
#define RES_EUVolumeDialog_Caption_Source 0x0000072d
#define RES_EUVolumeDialog_Choices_Source 0x0000072e
#define RES_EUVolumeDialog_Title_Source 0x000007bb
#define RES_VolumeLimit_EU_Dialog_Main_String 0x0dad0ba6
#define RES_VolumeLimit_EU_Dialog_Caption_String 0x0dad0ba7
#define RES_Dialog_On_String 0x0dad0234
#define RES_Dialog_Off_String 0x0dad0235
#define RES_SettingsMenu_EUVolumeLimit_String 0x0dad0b80
#define RES_DiskMode_Screen 0x0dad0e21
#define RES_DiskMode_ScreenLayout_Connected 0x0dad0e22
#define RES_DiskMode_ScreenLayout_Synchronizing 0x0dad0e23
#define RES_DiskMode_ScreenLayout_Disconnected 0x0dad0e24
#define RES_DiskMode_ScreenLayout_Loading 0x0dad0e25
#define RES_DiskMode_View 0x0dad0e15
#define RES_DiskMode_View_Connected 0x0dad0e1d
#define RES_DiskMode_View_Synchronizing 0x0dad0e1e
#define RES_DiskMode_View_Disconnected 0x0dad0e1f
#define RES_DiskMode_View_Loading 0x0dad0e20
#define RES_DiskMode_SyncIcon_Image 0x0dad0e16
#define RES_DiskMode_ConnectedIcon_Image 0x0dad0e17
#define RES_DiskMode_SyncArrows_Image 0x0dad0e18
#define RES_DiskMode_DisconnectIcon_Image 0x0dad0e19
#define RES_DiskMode_Text1 0x0dad0e1a
#define RES_DiskMode_Text2 0x0dad0e1b
#define RES_DiskMode_Progress_View 0x0dad0e1c
#define RES_DiskModeImage_SyncIcon 0x0dad0ad1
#define RES_DiskModeImage_ConnectedIcon 0x0dad0dfb
#define RES_DiskModeImage_DisconnectIcon 0x0dad0dfc
#define RES_DiskModeImage_SyncArrow1 0x0dad0dfd
#define RES_DiskModeImage_Progress_Empty_LeftCap 0x0dad0e0f
#define RES_DiskModeImage_Progress_Empty_RightCap 0x0dad0e10
#define RES_DiskModeImage_Progress_Empty_Fill 0x0dad0e11
#define RES_DiskModeImage_Progress_Full_LeftCap 0x0dad0e12
#define RES_DiskModeImage_Progress_Full_RightCap 0x0dad0e13
#define RES_DiskModeImage_Progress_Full_Fill 0x0dad0e14
#define RES_DiskMode_Arrows_Color 0x0dad0df2
#define RES_DiskMode_Text_Color 0x0dad0df1
#define RES_DiskModeLargeFont 0x0dad0035
#define RES_DiskModeSmallFont 0x0dad0036
#define RES_DiskMode_Connected_String 0x0dad0df3
#define RES_DiskMode_UseiTunesToEject_String 0x0dad0df4
#define RES_DiskMode_Synchronizing_String 0x0dad0df5
#define RES_DiskMode_PleaseWait_String 0x0dad0df6
#define RES_DiskMode_EjectingPleaseWait_String 0x0dad0df7
#define RES_DiskMode_EjectingYouMayDisconnect_String 0x0dad0df8
#define RES_DiskMode_Loading_String 0x0dad0df9
#define RES_DiskMode_SyncArrows_Source 0x0000088e
#define RES_DiskMode_Progress_Source 0x00000892
#define RES_DiskMode_SyncIcon_Source 0x0000088c
#define RES_DiskMode_ConnectedIcon_Source 0x0000088d
#define RES_DiskMode_DisconnectIcon_Source 0x0000088f
#define RES_DiskMode_Text1_Source 0x00000890
#define RES_DiskMode_Text2_Source 0x00000891
#define RES_DiskMode_Connected_Text1_Source 0x00000897
#define RES_DiskMode_Connected_Text2_Source 0x00000898
#define RES_DiskMode_Title_Source 0x0000089e
#define RES_DiskMode_Detail_Source 0x0000089f
#define RES_DiskMode_Disconnected_Text1_Source 0x000008a5
#define RES_DiskMode_Disconnected_Text2_Source 0x000008a6
#define RES_DiskMode_Loading_Text1_Source 0x000008ac
#define RES_DiskMode_Connected_StatusBar_Source 0x000008af
#define RES_DiskMode_Synchronizing_StatusBar_Source 0x000008b0
#define RES_DiskMode_Disconnected_StatusBar_Source 0x000008b1
#define RES_DiskMode_Loading_StatusBar_Source 0x000008b2
#define RES_DiskMode_iPod 0x0dad0dfa
#define RES_DiskMode_ScreenLayout_Connected_Instances 0x000001c1
#define RES_DiskMode_ScreenLayout_Synchronizing_Instances 0x000001c2
#define RES_DiskMode_ScreenLayout_Disconnected_Instances 0x000001c3
#define RES_DiskMode_ScreenLayout_Loading_Instances 0x000001c4
#define RES_DiskMode_Connected_StatusBar_Bindings 0x0000043b
#define RES_DiskMode_Synchronizing_StatusBar_Bindings 0x0000043e
#define RES_DiskMode_Disconnected_StatusBar_Bindings 0x00000441
#define RES_DiskMode_Loading_StatusBar_Bindings 0x00000444
#define RES_QuickScroll_Template 0x0dad01aa
#define RES_QuickScroll_Background 0x0dad01ab
#define RES_QuickScroll_123 0x0dad01ac
#define RES_QuickScroll_Text 0x0dad01ad
#define RES_QuickScroll_Font 0x0dad0007
#define RES_QuickScroll_Text_Color 0x0dad00d0
#define RES_System_QuickScroll_Image 0x0dad0126
#define RES_System_QuickScroll_123_Image 0x0dad0127
#define RES_NowPlaying_Music_Background_Template 0x0dad08c4
#define RES_NowPlaying_Music_Background_Template_Default 0x0dad08d0
#define RES_NowPlaying_White_Repeat_ImageView 0x0dad08c8
#define RES_NowPlaying_White_Shuffle_ImageView 0x0dad08c9
#define RES_NowPlaying_Classic_Shuffle_Image 0x0dad0868
#define RES_NowPlaying_Classic_Repeat_Image 0x0dad0869
#define RES_NowPlaying_Classic_Repeat_Once_Image 0x0dad086a
#define RES_CoverFlow_Screen 0x0dad05ec
#define RES_CoverFlow_Screen_Default 0x0dad05ed
#define RES_CoverFlow_Screen_DefaultNoTextNoStatusBar 0x0dad05f0
#define RES_CoverFlow_Screen_DefaultNoAlbumInfo 0x0dad05f1
#define RES_CoverFlow_Screen_Backside 0x0dad05f2
#define RES_CoverFlow_Screen_BacksideForCapture 0x0dad05f3
#define RES_CoverFlow_Template 0x0dad05dc
#define RES_CoverFlow_GLESView 0x0dad05dd
#define RES_CoverFlow_AlbumTitle_Text 0x0dad05de
#define RES_CoverFlow_AlbumArtist_Text 0x0dad05df
#define RES_CoverFlow_Template_Default 0x0dad05e0
#define RES_CoverFlow_Template_Classic 0x0dad05e1
#define RES_CoverFlow_Template_NoText 0x0dad05e2
#define RES_CoverFlow_Backside_Template 0x0dad05e3
#define RES_CoverFlow_Backside_Tracks_List 0x0dad05e9
#define RES_CoverFlow_Backside_Template_Default 0x0dad05eb
#define RES_NowPlaying_StatusBarWhite_Template 0x0dad05ee
#define RES_NowPlaying_StatusBarWhite_Template_Default 0x0dad05ef
#define RES_StatusBarWhite_Battery_View 0x0dad01a3
#define RES_GeniusMixes_Battery_View 0x0dad075b
#define RES_NowPlaying_StatusBar_Image 0x0dad0863
#define RES_StatusBar_Battery_View 0x0dad08d3
#define RES_About_Band_Image 0x0dad0ae0
#define RES_Alarms_Sleep_Timer_Screen 0x0dad0322
#define RES_Alarms_Sleep_Timer_Screen_Default 0x0dad0323
#define RES_MainMenus_Main_Screen_NikePlus 0x0dad079c
#define RES_MainMenus_Main_Screen_Speakers 0x0dad07a1
#define RES_MainMenus_Main_Screen_VoiceMemos 0x0dad07a4
#define RES_MainMenus_Main_Screen_Shuffle 0x0dad07c1
#define RES_MainMenus_Main_Screen_Backlight 0x0dad07c2
#define RES_MainMenus_Main_Screen_Sleep 0x0dad07c3
#define RES_VoiceMemoIcon_Template 0x0dad01f6
#define RES_SpeakersIcon_Template 0x0dad07a2
#define RES_PreviewArea_MainMenu_Shuffle_Template 0x0dad074a
#define RES_PreviewArea_MainMenu_Backlight_Template 0x0dad074f
#define RES_PreviewArea_MainMenu_Sleep_Template 0x0dad0754
#define RES_NikePlus_Swoosh_Icon_Template 0x0dad079d
#define RES_NikePlus_Apple_Icon_Template 0x0dad079f
#define RES_NikePlusBackground_Template 0x0dad01f9
#define RES_MediaLists_VariousArtists_String 0x0dad06f4
#define AudioDecoder_pause_method 0x8
#define AudioDecoder_resume_method 0xc
#define AudioDecoder_configure_method 0x10
#define AudioDecoder_close_method 0x14
#define AudioDecoder_defer_wake_method 0x18
#define AudioDecoder_wait_method 0x1c
#define AudioDecoder_decode_method 0x20
#define AudioDecoder_slot_2c_method 0x2c
#define AudioDecoder_halt_method 0x30
#define AudioDecoder_slot_34_method 0x34
#define AudioDecoder_schedule_method 0x38
#define AudioDecoder_unhalt_method 0x3c
#define AudioDecoderSlot_decoder 0x0
#define AudioDecoderSlot_selected 0x4
#define AudioPCMFlags_End 0x2
#define AudioPCMFlags_First 0x1
