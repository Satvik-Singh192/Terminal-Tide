#include<bits/stdc++.h>
#include <chrono>
#include <complex>
#include <filesystem>
using namespace std;

const float zero=0;
struct Particle{
    complex<float>pos;
    complex<float>vel;
    complex<float>force=complex(zero,zero);
    double density=1.0;
    bool iswall=false;
};
const float cell_size=2.0f;
int grid_width,grid_height;
vector<vector<int>> grid;
const float P=4.0f;
const float V=6.5f;


void render(const vector<Particle>&particles,int width,int height){
    const char glyphs[16]={//dis is gpt given cuz no way i am manually deciding 16 glyphs
        ' ','.','.','-',
        '\'','|','/','/',
        '\'','\\','|','\\',
        '_','\\','/','#'
    };
    vector<vector<bool>>occupied(height+1,vector<bool>(width+1,false));
    for(auto&p:particles){
        int x=round(p.pos.real());
        int y=round(p.pos.imag()/2.0f);
        if(x<0||y<0||x>width||y>height)continue;
        occupied[y][x]=true;
    }
    vector<string>canvas(height,string(width,' '));
    cout<<"\x1b[H";
    for(int y=0;y<height;y++){
        for(int x=0;x<width;x++){
            int mask=0;
            if(occupied[y][x])mask|=1;//0th bit -> top left
            if(occupied[y][x+1])mask|=2;//1tg bit-> top r
            if(occupied[y+1][x])mask|=4;//2ndbit ->bot l
            if(occupied[y+1][x+1])mask|=8;//3rd bit->bot r
            canvas[y][x]=glyphs[mask];
        }
    }
    for(auto&line:canvas)cout<<line<<'\n';
    cout<<"\x1b[J"<<flush;
}

void build_grid(vector<Particle>&pp){
    for(auto&cell:grid)cell.clear();
    for(int i=0;i<pp.size();i++){
        auto&p=pp[i];
        int cx=floor(p.pos.real()/cell_size);
        int cy=floor(p.pos.imag()/cell_size);
        if(cx<0||cx>=grid_width||cy<0||cy>=grid_height)continue;
        grid[cy*grid_width+cx].push_back(i);
    }
}
void calculate_density(vector<Particle>&particles){
    for(auto&p:particles){
        if(p.iswall){p.density=9.0;}
        else p.density=0.0;
        int cx=floor(p.pos.real()/cell_size);
        int cy=floor(p.pos.imag()/cell_size);

        for(int dx=-1;dx<=1;dx++){
            for(int dy=-1;dy<=1;dy++){
                int nx=cx+dx,ny=cy+dy;
                if(nx<0||nx>=grid_width||ny<0||ny>=grid_height)continue;
                for(auto&j:grid[ny*grid_width+nx]){
                    auto&q=particles[j];
                    float r2=norm(p.pos-q.pos);
                    if(r2>=4.0f)continue;
                    float r=sqrt(r2);float w=1.0f-(r/2.0f);
                    p.density+=w*w;
                }
            }
        }
    }
}

void calculate_forces(vector<Particle>&particles){//handles both pres and visc
    for(auto&p:particles){
        if(p.iswall||p.density<=0.0)continue;
        int cx=floor(p.pos.real()/cell_size);
        int cy=floor(p.pos.imag()/cell_size);

        for(int dx=-1;dx<=1;dx++){
            for(int dy=-1;dy<=1;dy++){
                int nx=cx+dx,ny=cy+dy;
                if(nx<0||nx>=grid_width||ny<0||ny>=grid_height)continue;

                for(auto&j:grid[ny*grid_width+nx]){
                    auto&q=particles[j];
                    if(&p==&q)continue;
                    auto delta=p.pos-q.pos;
                    float r2=norm(delta);
                    if(r2>=4.0f)continue;
                    float r=sqrt(r2);
                    float w=1.0f-r/2.0f;
                    float pressure=P*w*(p.density+q.density-3.0)/p.density;
                    p.force+=delta*pressure;

                    float viscosity=V*w/p.density;
                    p.force+=(q.vel-p.vel)*viscosity;
                }
            }
        }
    }
}
int main(int argc,char* argv[]){
    if(argc<2){
        cout<<"enter the filepath dude\n";return 1;
    }
    string raw=argv[1];
    filesystem::path p=filesystem::path(raw).lexically_normal();
    ifstream in(p);
    if(!in){
        cout<<"cant read the file given\n";return 1;
    }
    string line;//file top left origin
    int row=0,col=0,width=0,height;
    vector<Particle> particles;
    while(getline(in,line)){
        for(auto&c:line){
            if(c==' '){col++;continue;}
            Particle top=Particle{complex(float(col),float(row)),complex(zero,zero)};
            Particle bottom=Particle{complex(float(col),float(row+1)),complex(zero,zero)};
            if(c=='#'){
                top.iswall=true;bottom.iswall=true;
            }
            particles.push_back(top);particles.push_back((bottom));col++;
        }
        width=max(width,col);
        row+=2;col=0;
    }
    height=row/2;
    grid_width=ceil(width/cell_size);
    grid_height=ceil(2.0*height/cell_size);
    grid.resize(grid_width*grid_height);
    complex<float> g=complex(0.0f,0.7f);
    using clock=chrono::steady_clock;

    double time_between_frame=1000.0/30.0;
    double time_saved=0;//in ms
    auto last=clock::now();
    cout << "\x1b[?25l";//hide the cursor
    while(true){
        auto cur=clock::now();
        auto elapsed=cur-last;
        double ms_elapsed = std::chrono::duration<double, std::milli>(elapsed).count();
        time_saved+=ms_elapsed;
        while(time_saved>=time_between_frame){ //for 30 fps
            time_saved-=time_between_frame;
            build_grid(particles);
            calculate_density(particles);
            for(auto&p:particles){
                p.force=g; //clean the force from previous frame
            }
            calculate_forces(particles);
            for(auto&particle:particles){
                if(particle.iswall)continue;
                particle.vel+=particle.force*float(0.1);
            }
            for(auto&particle:particles){
                if(particle.iswall)continue;
                particle.pos+=particle.vel;
            }
            render(particles,width,height);
    
        }
        last=cur;
        this_thread::sleep_for(chrono::milliseconds(2));
    }
    

    return 0;
}