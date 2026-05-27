#include <stdio.h>                      

#define MAXVER 20                       
typedef char ElemType;              
typedef struct
{
        int kind;
    int vexnum;                          
    int arcnum;                          
    ElemType vex[MAXVER];               
    int arc[MAXVER][MAXVER];            
} AdjMatrix;


int visited[MAXVER];                    

int LocateVex(AdjMatrix *G, ElemType x)
{
    int i;                             
    for (i = 0; i < G->vexnum; i++)      
    {
        if (G->vex[i] == x)              /* 找到对应字符 */
        {
            return i;                    /* 返回下标 */
        }
    }
    return -1;                          
}

/* 清空 visited[]，为 DFS 做准备 */
void ClearVisited(AdjMatrix *G)
{
    int i;                               /* 循环变量 */
    for (i = 0; i < G->vexnum; i++)      /* 遍历所有顶点 */
    {
        visited[i] = 0;                  /* 全部标记为未访问 */
    }
}


/* 建立无向图（邻接矩阵） */
void CreGraph(AdjMatrix *G)
{
    int i, j;          
	   int n, e;                 
    int a, b;                         

    G->kind = 0;                         

    printf("请输入用户数 n(<=%d)：", MAXVER);
     scanf("%d", &n);                        

    if (n <= 0 || n > MAXVER)           
    {
        printf("n 不合法，建图失败！\n"); 
        G->vexnum = 0;                  
        G->arcnum = 0;                 
        return;                      
    }

    G->vexnum = n;                       /* 保存顶点数 */

    printf("请输入 %d 个用户标识(单字符，如 A B C ...)：\n", n);
    for (i = 0; i < n; i++)              /* 依次输入每个顶点 */
    {
        scanf(" %c", &G->vex[i]);       
    }

    /* 初始化邻接矩阵为 0（表示都不是好友） */
    for (i = 0; i < G->vexnum; i++)
    {
        for (j = 0; j < G->vexnum; j++)
        {
            G->arc[i][j] = 0;            /* 0 表示没有边 */
        }
    }

    printf("请输入好友关系数 e：");       
    scanf("%d", &e);                     /* 读入 e */

    if (e < 0)                           
    {
        printf("e 不合法，建图失败！\n");  /* 提示错误 */
        G->arcnum = 0;                   /* 边数置 0 */
        return;                          /* 返回 */
    }

    G->arcnum = e;                       

    printf("请依次输入 %d 条好友关系（下标 i j）：\n", e); /* 输入每条边 */
    printf("下标范围：0 ~ %d\n", G->vexnum - 1);          /* 提示下标范围 */

    for (i = 0; i < e; i++)              /* 循环输入 e 条边 */
    {
        scanf("%d%d", &a, &b);           /* 输入两个下标 */

      
        if (a < 0 || a >= G->vexnum || b < 0 || b >= G->vexnum || a == b)
        {
            printf("第 %d 条输入不合法，已忽略。\n", i + 1); 
            continue;              
        }

        G->arc[a][b] = 1;                /* a 与 b 是好友 */
        G->arc[b][a] = 1;             
    }

    printf("建图完成！\n");              /* 完成提示 */
}


void List(AdjMatrix *G)
{
    int i, j;                            /* 循环变量 */

    if (G->vexnum <= 0)                  /* 没有图 */
    {
        printf("当前还没有图，请先建图。\n"); /* 提示 */
        return;                          /* 返回 */
    }

    printf("\n顶点(用户)下标与名称：\n");  /* 输出顶点表 */
    for (i = 0; i < G->vexnum; i++)
    {
        printf("  %d -> %c\n", i, G->vex[i]); /* 输出映射 */
    }

    printf("\n邻接矩阵(1表示好友，0表示非好友)：\n");
    printf("   ");                      
    for (i = 0; i < G->vexnum; i++)
    {
        printf("%3c", G->vex[i]);        /* 输出列标题 */
    }
    printf("\n");

    for (i = 0; i < G->vexnum; i++)
    {
        printf("%3c", G->vex[i]);        /* 输出行标题 */
        for (j = 0; j < G->vexnum; j++)
        {
            printf("%3d", G->arc[i][j]); /* 输出矩阵元素 */
        }
        printf("\n");
    }
    printf("\n");
}



void DFS(AdjMatrix *G, int v)
{
    int i;                               /* 循环变量 */

    printf("%3c", G->vex[v]);            /* 访问 v：输出顶点信息 */
    visited[v] = 1;                      /* 标记 v 已访问 */

    for (i = 0; i < G->vexnum; i++)      /* 扫描所有邻接点 i */
    {
        if (!visited[i] && G->arc[v][i]) 
        {
            DFS(G, i);                   /* 递归访问 i */
        }
    }
}

/* DFS 遍历整张图（可能非连通） */
void DFSGraph(AdjMatrix *G)
{
    int i;                               /* 循环变量 */

    if (G->vexnum <= 0)                  /* 没有图 */
    {
        printf("当前还没有图，请先建图。\n");
        return;
    }

    ClearVisited(G);                     /* 清空访问标记 */

    printf("DFS遍历结果：");
    for (i = 0; i < G->vexnum; i++)      /* 对每个顶点 */
    {
        if (!visited[i])                 /* 若未访问 */
        {
            DFS(G, i);                   /* 从该顶点出发 DFS */
        }
    }
    printf("\n");
}


void DFSFromOne(AdjMatrix *G)
{
    int idx;                             /* 用户下标 */
    ElemType name;                       /* 用户字符 */

    if (G->vexnum <= 0)
    {
        printf("当前还没有图，请先建图。\n");
        return;
    }

    printf("请输入要从哪个用户开始DFS（输入用户字符，如 A）：");
    scanf(" %c", &name);

    idx = LocateVex(G, name);//知道用户字符name找下标idx 
    if (idx == -1)
    {
        printf("找不到该用户！\n");
        return;
    }

    ClearVisited(G);
    printf("从 %c 出发 DFS：", name);
    DFS(G, idx);
    printf("\n");
}





void BiInsertSortRec(int idx[], int key[], int n, AdjMatrix *G)
{
    int i;                               
    int j;                               
    int low;                             
    int high;                            
    int mid;                           
    for (i = 2; i <= n; i++)             
    {
        key[0] = key[i];                 
        idx[0] = idx[i];               

        low = 1;                         
        high = i - 1;                  

        while (low <= high)              
        {
            mid = (low + high) / 2;      /* 取中点 */

           
            if (key[0] > key[mid])
            {
                high = mid - 1;          /* 往左找位置 */
            }
            else if (key[0] < key[mid])
            {
                low = mid + 1;           /* 往右找位置 */
            }
            else
            {
               
                if (G->vex[idx[0]] < G->vex[idx[mid]])
                {
                    high = mid - 1;      /* 名字更小，往前插 */
                }
                else
                {
                    low = mid + 1;       /* 否则往后插 */
                }
            }
        }

    
        for (j = i - 1; j >= high + 1; j--) /* 整体后移一格 */
        {
            key[j + 1] = key[j];        
            idx[j + 1] = idx[j];        
        }

        key[high + 1] = key[0];         
        idx[high + 1] = idx[0];          /* 插入哨兵下标 */
    }
}


void RecommendFriends(AdjMatrix *G)
{
    ElemType name;                       
    int u;                              
    int cand;                          
    int k;                               
    int common;                         

   
    int recIdx[MAXVER + 1];            

    int recKey[MAXVER + 1];        

    int recCount;                        /* 候选人数量 */

    int i;                               /* 输出循环变量 */

    if (G->vexnum <= 0)
    {
        printf("当前还没有图，请先建图。\n");
        return;
    }

    printf("请输入需要推荐的用户（输入用户字符，如 A）：");
    scanf(" %c", &name);

    u = LocateVex(G, name);
    if (u == -1)
    {
        printf("找不到该用户！\n");
        return;
    }

    recCount = 0;                        


    for (cand = 0; cand < G->vexnum; cand++)//cand 候选人下标
    {
        if (cand == u)                   /* 不推荐自己 */ 
        {
            continue;
        }

        if (G->arc[u][cand] == 1)      
        {
            continue;
        }

        common = 0;                

    
        for (k = 0; k < G->vexnum; k++)// k 共同好友下标 
        {
            if (G->arc[u][k] == 1 && G->arc[cand][k] == 1)
            {
                common++;                
            }//common共同好友数 
        }

        if (common > 0)                 
        {
            recCount++;                 
            recIdx[recCount] = cand;     /* 记录候选人下标 */
            recKey[recCount] = common;   /* 记录共同好友数 */
        }//把第 recCount 个推荐候选人记录下来。
    }

    if (recCount == 0)
    {
        printf("用户 %c 暂时没有可推荐的好友。\n", G->vex[u]);
        return;
    }

    /* 用折半插入排序：按共同好友数降序排列 */
    BiInsertSortRec(recIdx, recKey, recCount, G);

    /* 输出推荐列表 */
    printf("\n给用户 %c 的推荐列表（共同好友数从大到小）：\n", G->vex[u]);//u 是当前用户的下标（比如 0）
    for (i = 1; i <= recCount; i++)
    {
        printf("  推荐好友 %c（共同好友数 %d）\n", G->vex[recIdx[i]], recKey[i]);//输出第 i 个被推荐的人的名字。
     
    }
    printf("\n");
}

void PrintMenu(void)
{
    printf("====================================\n");
    printf(" 实训10：好友推荐（邻接矩阵+DFS+折半插入排序）\n");
    printf("====================================\n");
    printf("1. 建图（输入用户和好友关系）\n");
    printf("2. 输出邻接矩阵（检查输入）\n");
    printf("3. DFS遍历（整张图）\n");
    printf("4. DFS遍历（从某个用户出发）\n");
    printf("5. 好友推荐（折半插入排序输出）\n");
    printf("0. 退出\n");
    printf("请选择：");
}

int main(void)
{
    AdjMatrix G;                         /* 图变量 */
    int choice;                         

    G.vexnum = 0;                       
    G.arcnum = 0;                     
    G.kind = 0;                          /* 无向图 */

    while (1)                           
    {
        PrintMenu();                     /* 打印菜单 */
        scanf("%d", &choice);         

        if (choice == 0)                 /* 退出 */
        {
            printf("已退出。\n");
            break;
        }
        else if (choice == 1)          
        {
            CreGraph(&G);
        }
        else if (choice == 2)      
        {
            List(&G);
        }
        else if (choice == 3)        
        {
            DFSGraph(&G);
        }
        else if (choice == 4)          
        {
            DFSFromOne(&G);
        }
        else if (choice == 5)            /* 好友推荐 */
        {
            RecommendFriends(&G);
        }
        else                             /* 非法输入 */
        {
            printf("无效选择，请重新输入。\n");
        }

        printf("\n");                    /* 空行更清晰 */
    }

    return 0;                            /* 正常结束 */
}

