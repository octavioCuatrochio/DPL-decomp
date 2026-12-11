import json, os, shutil, collections

src='/tmp/opencode/dpl'
dst='/home/battlestation/Desktop/DPL/Driver - Parallel Lines (Feb 6, 2006 20/Driver Parallel Lines (PS2 Review Code February 2006 DONGLED)/_DEBUG_SYMBOLS'
os.makedirs(dst, exist_ok=True)
for f in ['all.json','functions.cpp','types.cpp','globals.cpp','labels.cpp','functions.csv','lines.csv','sources.txt','vu_lines.csv','symtab_funcs.txt']:
    shutil.copy2(os.path.join(src,f), os.path.join(dst,f))

j=json.load(open(src+'/all.json'))
fs=j['functions']; types=j['data_types']
structs=[t for t in types if t['type'].get('descriptor') in ('struct','union')]
fields=sum(len(t['type'].get('fields') or []) for t in structs)
methods=sum(len(t['type'].get('member_functions') or []) for t in structs)
enumc=sum(len(t['type'].get('constants') or []) for t in types if t['type'].get('descriptor')=='enum')
stats={
 "elf": "SLES_535.56",
 "sha256": "024b78b2ed45ecebfe094fb17ea5a20f1ec1e0b40d2c7dcf20c8cd2565a71b7c",
 "build": "Driver 4 / Driver: Parallel Lines (PS2), review build, SYSTEM.CNF dated 2006-02-06, PAL",
 "debug_sections": {".mdebug":92779648,".stab":58836,".stabstr":338,".symtab":354032,".strtab":827917},
 "counts": {
   "functions_total":len(fs),
   "functions_with_address":sum('address' in f for f in fs),
   "functions_with_size":sum('size' in f for f in fs),
   "functions_with_line_info":sum(bool(f.get('line_numbers')) for f in fs),
   "functions_with_parameters":sum(bool(f.get('parameter_variables')) for f in fs),
   "functions_with_locals":sum(bool(f.get('local_variables')) for f in fs),
   "functions_with_source_path":sum(bool(f.get('relative_path')) for f in fs),
   "line_number_entries":sum(len(f.get('line_numbers',[])) for f in fs),
   "parameters":len(j['parameter_variables']),
   "local_variables":len(j['local_variables']),
   "data_types":len(types),
   "structs_and_unions":len(structs),
   "struct_fields":fields,
   "member_functions":methods,
   "enums":sum(1 for t in types if t['type'].get('descriptor')=='enum'),
   "enum_constants":enumc,
   "globals":len(j['global_variables']),
   "globals_with_address":sum(1 for g in j['global_variables'] if g.get('address') is not None),
   "source_files":len(j['source_files']),
   "labels":len(j['labels']),
   "text_bytes":0x2da688,
   "function_size_coverage_bytes":sum(f.get('size',0) for f in fs if 'address' in f),
 },
 "mdebug_header": {
   "files":956,"procedures":18371,"local_symbols":1330576,"external_symbols":14582,
   "aux_entries":37698,"string_bytes":74635587
 },
 "vu_line_entries":4862
}
json.dump(stats, open(dst+'/stats.json','w'), indent=2)
print(json.dumps(stats['counts'], indent=1))
