#ifndef GUARD_FIELD_SPECIAL_SCENE_H
#define GUARD_FIELD_SPECIAL_SCENE_H

void ExecuteTruckSequence(void);
struct ScriptContext;
void WarpIntoMovingTruck(struct ScriptContext *ctx);
void EndTruckSequence(u8 taskId);
void FieldCB_ShowPortholeView(void);

#endif // GUARD_FIELD_SPECIAL_SCENE_H
