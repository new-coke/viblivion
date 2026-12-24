// Included after CompileFiles has indexed the actual plugin records.
{
    auto* world = dynamic_cast<TESWorldSpace*>(TESForm::GetFormByNumericID(0x3C));
    auto* child = dynamic_cast<TESWorldSpace*>(TESForm::GetFormByNumericID(0x2C108));
    if (!world || !child || child->GetParent() != world)
        ExitProcess(2);
    if (auto* owner = GetListFile((char*)"MergedLOD.esm"))
    {
        const UInt32 slot = owner->GetCompileIndex();
        TESFile reader(owner->GetPath(), "HeaderPairs.bin", NiFile::READ_ONLY);
        reader.SetCompileIndex(slot);
        if (!reader.GenIndexTable(GetFileList(), false) || !reader.OpenTES(NiFile::READ_ONLY, false))
            ExitProcess(5);
        for (UInt32 local : {0x150u, 0x7ffu, 0x800u})
        {
            if (!reader.NextForm(false) || reader.GetTESForm() != CELL_ID)
                ExitProcess(6);
            const UInt32 id = reader.GetFormData()->iFormID;
            if (!reader.NextForm(false) || reader.GetTESForm() != GRUP_ID || reader.GetFormData()->flags != id)
                ExitProcess(7);
            const UInt32 expected = local <= 0x7ff ? local : PluginFormID::Find(slot, local);
            if (!id || id != expected ||
                (slot >= PluginFormID::FirstExtended && local < 0x800 && PluginFormID::Find(slot, local)))
                ExitProcess(8);
        }

        // An exported texture can move, be ambiguous across slots or be absent.
        TESForm* model = TESForm::GetFormByNumericID(PluginFormID::Find(slot, 0xfcf));
        if (!model)
            ExitProcess(9);
        unsigned probes = 0;
        auto exists = [&](UInt32 id) {
            ++probes;
            return id == 0x05000fcf || id == 0x06000fcf || id == 0x07000fcf;
        };
        if (PluginAssetID::ForFace(*model, 0, exists) != 0x05000fcf ||
            PluginAssetID::ForFace(*model, 1, exists) != PluginFormID::Invalid ||
            PluginAssetID::ForFace(*model, 2, exists) != PluginFormID::Invalid || probes != 0)
            ExitProcess(10);
    }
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
                fprintf(report, " %.4f %.4f %.4f %.4f %.4f %.4f %.4f", rows->Locations.GetAt(0),
                        rows->Locations.GetAt(1), rows->Locations.GetAt(2), rows->Rotations.GetAt(0),
                        rows->Rotations.GetAt(1), rows->Rotations.GetAt(2), rows->Colors.GetAt(0));
        }
        fputc('\n', report);
    };
    for (const char* name : {"tower", "wrong-slot", "wrong-model", "off-center", "rotated", "scaled", "duplicate",
                             "multiple", "truncated"})
        checkCell(name, world, 15, 35, GridDistant::LOAD_OBJECTS);
    checkCell("tower-child", child, 15, 35, GridDistant::LOAD_BOTH);
    checkCell("trees-only", world, 15, 35, GridDistant::LOAD_TREES);
    checkCell("negative", world, -1, -4, GridDistant::LOAD_BOTH);
    ExitProcess(fclose(report) == 0 ? 0 : 5);
}
