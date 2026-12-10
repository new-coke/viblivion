// Included after CompileFiles has indexed the actual plugin records.
{
    auto* world = dynamic_cast<TESWorldSpace*>(TESForm::GetFormByNumericID(0x3C));
    auto* child = dynamic_cast<TESWorldSpace*>(TESForm::GetFormByNumericID(0x2C108));
    if (!world || !child || child->GetParent() != world)
        ExitProcess(2);
    FILE* report = fopen("cells.txt", "w");
    if (!report)
        ExitProcess(3);
    auto checkCell = [&](const char* fixture, TESWorldSpace* space, int x, int y, GridDistant::LoadType type) {
        DISTANT_LOD_DATA cell;
        char path[MAX_PATH];
        snprintf(path, sizeof(path), "DistantLOD\\%s.lod", fixture);
        BSFile* file = FileFinder::GetBSFile(path, NiFile::READ_ONLY, 2048, 1);
        if (!file)
            ExitProcess(4);
        space->LoadDistant3DForCell(x, y, &cell.DataMap, type, file);
        fprintf(report, "%s %u", fixture, cell.DataMap.GetCount());
        auto it = cell.DataMap.GetFirstPos();
        while (it)
        {
            TESBoundObject* base;
            DISTANT_3D_DATA* rows;
            cell.DataMap.GetNext(it, base, rows);
            const auto key = PluginFormID::Decode(base->GetFormID());
            fprintf(report, " %u %u %u", key.slot, key.local, rows->iCount);
            if (rows->iCount)
                fprintf(report, " %.4f %.4f %.4f %.4f %.4f %.4f %.4f",
                        rows->Locations.GetAt(0), rows->Locations.GetAt(1), rows->Locations.GetAt(2),
                        rows->Rotations.GetAt(0), rows->Rotations.GetAt(1), rows->Rotations.GetAt(2),
                        rows->Colors.GetAt(0));
        }
        fputc('\n', report);
    };
    for (const char* name : {"tower", "wrong-slot", "wrong-model", "off-center", "rotated", "scaled",
                             "duplicate", "multiple", "truncated"})
        checkCell(name, world, 15, 35, GridDistant::LOAD_OBJECTS);
    checkCell("tower-child", child, 15, 35, GridDistant::LOAD_BOTH);
    checkCell("trees-only", world, 15, 35, GridDistant::LOAD_TREES);
    checkCell("negative", world, -1, -4, GridDistant::LOAD_BOTH);
    ExitProcess(fclose(report) == 0 ? 0 : 5);
}
