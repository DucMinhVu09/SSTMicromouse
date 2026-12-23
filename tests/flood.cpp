// Host-only verification. Only the serial warning sink is stubbed.
#include <cassert>
#include <iostream>
#include <queue>
#include <random>
#include <vector>
#include <algorithm>
#define F(x) x
struct {void println(const char* p){std::cerr<<p<<"\n";}} Serial;
#include "../firmware/mazerunner-core/maze.h"
int main(){
 std::mt19937 gen(34);
 for(int k=0;k<200;k++){
   Maze m;
   m.set_goal(Location(7,7));m.initialise();
   std::vector<int> edges[256];
   for(int y=0;y<16;y++) for(int x=0;x<16;x++){
     int i=x+16*y;
     for(Heading dir:{NORTH,EAST}){
       if((dir==NORTH && y==15)||(dir==EAST && x==15))continue;
       int j=i+(dir==NORTH?16:1);
       bool pass=i==0 ? dir==NORTH : int(gen()%100)<35+k%65;
       if(pass){edges[i].push_back(j);edges[j].push_back(i);}
       m.update_wall_state(Location(x,y),dir,pass?EXIT:WALL);
     }
   }
   m.set_mask(MASK_CLOSED); m.flood(m.goal());assert(!m.flood_queue_overflow());
   std::queue<int> q; q.push(119);
   std::vector<int> dist(256,255); dist[119]=0;
   while(!q.empty()){
     int u=q.front();q.pop();
     for(int v:edges[u]) if(dist[v]>dist[u]+1){dist[v]=dist[u]+1;q.push(v);}
   }
   for(int i=0;i<256;i++)assert(m.cost(Location(i%16,i/16))==dist[i]);
 }
 std::cout<<"PASS: 200 synthetic maps, 51200 cell costs checked against BFS.\n";
}
