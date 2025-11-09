#include <iostream>
#include <vector>
#include <string>
#include <filesystem>
#include <fstream>
#include <sstream>

namespace fs = std::filesystem;

struct Entry { std::string name, path, permissions, mtime; bool isDirectory=false; uint64_t size=0; };

class FileManager {
public:
    std::vector<Entry> list(const std::string &path, bool showHidden=false) {
        std::vector<Entry> out;
        try {
            for (auto &p : fs::directory_iterator(path)) {
                Entry e;
                e.path = p.path().string();
                e.name = p.path().filename().string();
                e.isDirectory = fs::is_directory(p.path());
                e.size = fs::is_regular_file(p.path()) ? fs::file_size(p.path()) : 0;
                auto ftime = fs::last_write_time(p.path());
                auto sctp = std::chrono::time_point_cast<std::chrono::system_clock::duration>(
                    ftime - fs::file_time_type::clock::now() + std::chrono::system_clock::now());
                std::time_t cftime = std::chrono::system_clock::to_time_t(sctp);
                e.mtime = std::string(std::ctime(&cftime));
                if (!showHidden && e.name.size() && e.name[0]=='.') continue;
                out.push_back(e);
            }
        } catch (const std::exception &ex) { std::cerr<<"list error: "<<ex.what()<<"\n"; }
        return out;
    }
    bool createFile(const std::string &path) { std::ofstream ofs(path); if(!ofs) return false; ofs.close(); return true; }
    bool createDirectory(const std::string &path) { try{ return fs::create_directory(path);}catch(...){return false;} }
    bool removePath(const std::string &path) { try{ return fs::remove_all(path)>0; }catch(...){return false;} }
    bool copyFile(const std::string &src,const std::string &dst){ try{ fs::copy_file(src,dst,fs::copy_options::overwrite_existing); return true;}catch(...){return false;} }
    bool movePath(const std::string &src,const std::string &dst){ try{ fs::rename(src,dst); return true;}catch(...){return false;} }
};

class ConsoleUI { public:
    void showListing(const std::vector<Entry> &entries){ for(const auto &e:entries){ std::cout << (e.isDirectory?"[D] ":"[F] ")<<e.name; if(!e.isDirectory) std::cout<<" ("<<e.size<<" bytes)"; std::cout<<"\n"; } }
    void showMessage(const std::string &msg){ std::cout<<msg<<"\n"; }
    std::string prompt(const std::string &cwd){ std::string line; std::cout<<cwd<<" $ "; std::getline(std::cin,line); return line; }
};

int main(){ FileManager fm; ConsoleUI ui; std::string cwd = fs::current_path().string();
    while(true){ std::string line = ui.prompt(cwd); if(line.empty()) continue; std::istringstream iss(line); std::string cmd; iss>>cmd;
        if(cmd=="exit") break;
        else if(cmd=="ls"){ auto list = fm.list(cwd,false); ui.showListing(list); }
        else if(cmd=="pwd") ui.showMessage(cwd);
        else if(cmd=="cd"){ std::string arg; iss>>arg; if(arg.empty()) arg = std::getenv("HOME"); try{ fs::current_path(arg); cwd = fs::current_path().string(); }catch(...){ ui.showMessage("cd failed"); } }
        else if(cmd=="touch"){ std::string f; iss>>f; if(f.empty()) ui.showMessage("touch: specify filename"); else if(fm.createFile(cwd+"/"+f)) ui.showMessage("file created"); else ui.showMessage("create failed"); }
        else if(cmd=="mkdir"){ std::string d; iss>>d; if(d.empty()) ui.showMessage("mkdir: specify dir"); else if(fm.createDirectory(cwd+"/"+d)) ui.showMessage("dir created"); else ui.showMessage("mkdir failed"); }
        else if(cmd=="rm"){ std::string p; iss>>p; if(p.empty()) ui.showMessage("rm: specify path"); else if(fm.removePath(cwd+"/"+p)) ui.showMessage("removed"); else ui.showMessage("rm failed"); }
        else if(cmd=="cp"){ std::string s,t; iss>>s>>t; if(s.empty()||t.empty()) ui.showMessage("cp src dst"); else if(fm.copyFile(cwd+"/"+s,cwd+"/"+t)) ui.showMessage("copied") ; else ui.showMessage("cp failed"); }
        else if(cmd=="mv"){ std::string s,t; iss>>s>>t; if(s.empty()||t.empty()) ui.showMessage("mv src dst"); else if(fm.movePath(cwd+"/"+s,cwd+"/"+t)) ui.showMessage("moved"); else ui.showMessage("mv failed"); }
        else if(cmd=="help"){ ui.showMessage("Commands: ls, pwd, cd, touch, mkdir, rm, cp, mv, help, exit"); }
        else ui.showMessage("Unknown command. Type 'help'.");
    }
    return 0;
}