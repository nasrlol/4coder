#include <errno.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

// The file contains this header, glyph bounds, advances, R8 atlas pixels and a checksum.
// Bump the version when the rasterizer, packing rules or serialized layout changes.
struct Font_Cache_Header{
    u64 key;
    u32 version;
    u32 glyph_count;
    Vec3_i32 dim;
    Face_Metrics metrics;
    Glyph_Bounds white;
};

static const u32 font_cache_version = 1;
static const u64 font_cache_limit = 64ull << 20;

struct Font_Cache_File{
    char path[PATH_MAX];
    u64 key;
};

internal Font_Cache_File
font_cache_file(const char *font_path, Face_Load_Parameters params, u32 pixel_size, FT_Library ft){
    Font_Cache_File file = {};
    struct stat st;
    if (stat(font_path, &st) != 0 || !S_ISREG(st.st_mode)){ return file; }
    const char *root = getenv("XDG_CACHE_HOME");
    const char *suffix = "";
    if (!root || root[0] != '/'){
        root = getenv("HOME");
        if (!root || root[0] != '/'){ return file; }
        suffix = "/.cache";
    }
    int major, minor, patch;
    FT_Library_Version(ft, &major, &minor, &patch);
    const char *props = getenv("FREETYPE_PROPERTIES");
    if (!props){ props = ""; }
    u64 settings[] = {
        table_hash_u8((u8*)font_path, strlen(font_path)), pixel_size, params.aa_mode,
        params.hinting != 0, params.bold != 0, params.italic != 0, params.underline != 0,
    };
    u64 slot = table_hash_u64(settings, ArrayCount(settings));
    u64 identity[] = {
        slot, (u64)st.st_dev, (u64)st.st_ino, (u64)st.st_size,
        (u64)st.st_ctim.tv_sec, (u64)st.st_ctim.tv_nsec,
        (u64)major, (u64)minor, (u64)patch, table_hash_u8((u8*)props, strlen(props)),
    };
    file.key = table_hash_u64(identity, ArrayCount(identity));
    int n = snprintf(file.path, sizeof(file.path), "%s%s/4coder/fonts/%016llx.atlas",
                     root, suffix, (unsigned long long)slot);
    if (n < 0 || n >= (int)sizeof(file.path)){ file.path[0] = 0; }
    return file;
}

internal u64
font_cache_size(u32 count, Vec3_i32 dim){
    if (dim.x <= 0 || dim.x > 1024 || dim.y <= 0 || dim.y > 1024 ||
        dim.z <= 0 || dim.z > 2048){ return 0; }
    u64 size = sizeof(Font_Cache_Header) + count*(sizeof(Glyph_Bounds) + sizeof(f32)) +
               (u64)dim.x*dim.y*dim.z + sizeof(u64);
    return size <= font_cache_limit ? size : 0;
}

internal bool
font_cache_load(Arena *arena, const Font_Cache_File *file, Face *face){
    if (!file->path[0]){ return false; }
    FILE *in = fopen(file->path, "rb");
    if (!in){ return false; }
    Temp_Memory_Block temp(arena);
    Font_Cache_Header header;
    u32 count = face->advance_map.index_count;
    struct stat st;
    bool valid = fread(&header, sizeof(header), 1, in) == 1 &&
                 header.version == font_cache_version && header.key == file->key &&
                 header.glyph_count == count && fstat(fileno(in), &st) == 0;
    u64 size = valid ? font_cache_size(count, header.dim) : 0;
    u8 *data = 0;
    if (size && (u64)st.st_size == size){
        data = push_array(arena, u8, size);
        memcpy(data, &header, sizeof(header));
        if (fread(data + sizeof(header), 1, size - sizeof(header), in) != size - sizeof(header)){
            data = 0;
        }
    }
    fclose(in);
    if (!data){ return false; }
    u64 checksum;
    memcpy(&checksum, data + size - sizeof(checksum), sizeof(checksum));
    if (checksum != table_hash_u8(data, size - sizeof(checksum))){ return false; }
    u32 texture = graphics_get_texture(header.dim, TextureKind_Mono);
    if (!texture){ return false; }
    u8 *bounds = data + sizeof(header);
    u8 *advances = bounds + count*sizeof(Glyph_Bounds);
    u8 *pixels = advances + count*sizeof(f32);
    graphics_fill_texture(TextureKind_Mono, texture, V3i32(0, 0, 0), header.dim, pixels);
    memcpy(face->bounds, bounds, count*sizeof(Glyph_Bounds));
    memcpy(face->advance_map.advance, advances, count*sizeof(f32));
    face->metrics = header.metrics;
    face->white = header.white;
    face->texture_kind = TextureKind_Mono;
    face->texture = texture;
    face->texture_dim = V3f32(header.dim);
    return true;
}

internal void
font_cache_store(const Font_Cache_File *file, Face *face, Vec3_i32 dim, u8 *data, u64 size){
    char path[PATH_MAX];
    int n = snprintf(path, sizeof(path), "%s.XXXXXX", file->path);
    if (n < 0 || n >= (int)sizeof(path)){ return; }
    int fd = mkstemp(path);
    if (fd < 0 && errno == ENOENT){
        for (char *p = path + 1; *p; ++p){
            if (*p != '/'){ continue; }
            *p = 0;
            int result = mkdir(path, 0700);
            *p = '/';
            if (result < 0 && errno != EEXIST){ return; }
        }
        snprintf(path, sizeof(path), "%s.XXXXXX", file->path);
        fd = mkstemp(path);
    }
    if (fd < 0){ return; }
    Font_Cache_Header header = {};
    header.version = font_cache_version;
    header.key = file->key;
    header.glyph_count = face->advance_map.index_count;
    header.dim = dim;
    header.metrics = face->metrics;
    header.white = face->white;
    u8 *bounds = data + sizeof(header);
    memcpy(data, &header, sizeof(header));
    memcpy(bounds, face->bounds, header.glyph_count*sizeof(Glyph_Bounds));
    memcpy(bounds + header.glyph_count*sizeof(Glyph_Bounds), face->advance_map.advance, header.glyph_count*sizeof(f32));
    u64 checksum = table_hash_u8(data, size - sizeof(u64));
    memcpy(data + size - sizeof(u64), &checksum, sizeof(checksum));
    FILE *out = fdopen(fd, "wb");
    bool saved = false;
    if (out){
        saved = fwrite(data, 1, size, out) == size;
        if (fclose(out) != 0){ saved = false; }
    }
    else{ close(fd); }
    if (!saved || rename(path, file->path) != 0){ unlink(path); }
}
